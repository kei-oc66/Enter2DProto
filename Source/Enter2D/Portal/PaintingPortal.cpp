#include "PaintingPortal.h"

#include "Camera/PlayerCameraManager.h"
#include "Components/BoxComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "TimerManager.h"
#include "Enter2DCharacter.h"
#include "Core/PaintingRules.h"
#include "EngineUtils.h"
#include "PaintingVariant.h"

APaintingPortal::APaintingPortal() {
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.1f; // preview refreshes ~10 times per second

	FrameMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FrameMesh"));
	SetRootComponent(FrameMesh);

	CanvasMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CanvasMesh"));
	CanvasMesh->SetupAttachment(FrameMesh);
	CanvasMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetupAttachment(FrameMesh);
	Trigger->SetBoxExtent(FVector(100.f, 100.f, 150.f));
	Trigger->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &APaintingPortal::OnTriggerOverlap);

	Capture = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("Capture"));
	Capture->SetupAttachment(FrameMesh);
	Capture->bCaptureEveryFrame = false;
	Capture->bCaptureOnMovement = false;
	Capture->CaptureSource = ESceneCaptureSource::SCS_FinalColorLDR;
	Capture->FOVAngle = 90.f; // same as the default player camera
}

void APaintingPortal::BeginPlay() {
	Super::BeginPlay();

	if (bEntersPainting) {
		Trigger->SetGenerateOverlapEvents(TargetPoint != nullptr);
		if (TargetPoint != nullptr) {
			ApplyContextToVariants(PaintingId, RoomContext);
		}
		SetupPreview();
	}

	if (bEntersPainting) {
		Trigger->SetGenerateOverlapEvents(TargetPoint != nullptr);
		SetupPreview();
	} else {
		SetActorTickEnabled(false);
		CanvasMesh->SetHiddenInGame(true);
	}
}

void APaintingPortal::SetupPreview() {
	// Frames without a painting or without a canvas material show nothing
	if (!bEntersPainting || TargetPoint == nullptr || CanvasMaterial == nullptr) {
		ClearPreview();
		return;
	}

	CanvasMesh->SetHiddenInGame(false);

	if (RenderTarget == nullptr) {
		RenderTarget = NewObject<UTextureRenderTarget2D>(this);
		RenderTarget->InitAutoFormat(PreviewWidth, PreviewHeight);
		RenderTarget->Filter = TextureFilter::TF_Nearest;
		RenderTarget->UpdateResourceImmediate(true);
		Capture->TextureTarget = RenderTarget;

		CanvasMID = CanvasMesh->CreateDynamicMaterialInstance(0, CanvasMaterial);
		if (CanvasMID != nullptr) {
			CanvasMID->SetTextureParameterValue(TEXT("PaintingTex"), RenderTarget);
		}
	}

	// Place the capture camera exactly where the in-game camera will sit once inside the painting:
	// on the -Y side of the landing point, looking toward +Y.
	Capture->SetAbsolute(true, true, false);
	Capture->SetWorldLocationAndRotation(
		TargetPoint->GetActorLocation() + FVector(0.f, -PreviewDistance, 0.f) + PreviewOffset,
		FRotator(0.f, 90.f, 0.f));

	// Same look as inside the painting (clears whatever the previous painting used)
	Capture->PostProcessSettings.WeightedBlendables.Array.Empty();
	Capture->PostProcessBlendWeight = 0.f;
	if (Rules != nullptr && Rules->PostProcessMaterial != nullptr) {
		Capture->PostProcessSettings.AddBlendable(Rules->PostProcessMaterial, 1.f);
		Capture->PostProcessBlendWeight = 1.f;
	}

	SetActorTickEnabled(true);
	Capture->CaptureScene(); // one capture right away so the canvas is never blank
}

void APaintingPortal::ClearPreview() {
	SetActorTickEnabled(false);
	CanvasMesh->SetHiddenInGame(true);
}

void APaintingPortal::Tick(float DeltaSeconds) {
	Super::Tick(DeltaSeconds);

	if (RenderTarget == nullptr || TargetPoint == nullptr) {
		return;
	}

	// Only render when the player is close enough to see the painting
	const APawn* Pawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (Pawn != nullptr && FVector::DistSquared(Pawn->GetActorLocation(), GetActorLocation()) < FMath::Square(ActivationDistance)) {
		Capture->CaptureScene();
	}
}

bool APaintingPortal::TakePainting(FPaintingContent& Out) {
	if (!bEntersPainting || TargetPoint == nullptr || bBusy) {
		return false;
	}

	Out.Target = TargetPoint;
	Out.Rules = Rules;

	Out.PaintingId = PaintingId;
	ApplyContextToVariants(PaintingId, NAME_None);
	PaintingId = NAME_None;

	TargetPoint = nullptr;
	Rules = nullptr;

	Trigger->SetGenerateOverlapEvents(false);
	ClearPreview();

	OnPaintingChanged.Broadcast(PaintingId);

	return true;
}

bool APaintingPortal::HangPainting(const FPaintingContent& In) {
	if (!bEntersPainting || TargetPoint != nullptr || In.Target == nullptr) {
		return false;
	}

	TargetPoint = In.Target;
	Rules = In.Rules;

	PaintingId = In.PaintingId;
	ApplyContextToVariants(PaintingId, RoomContext);

	Trigger->SetGenerateOverlapEvents(true);
	SetupPreview();

	OnPaintingChanged.Broadcast(PaintingId);

	return true;
}

void APaintingPortal::GetHallLanding(FVector& OutLocation, FRotator& OutRotation) const {
	FVector Loc = GetActorLocation() + GetActorForwardVector() * ExitDistance;

	// Drop down to the floor, then raise by roughly the capsule half height
	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(HallLandingTrace), false, this);
	if (GetWorld()->LineTraceSingleByChannel(Hit, Loc, Loc - FVector(0.f, 0.f, 1000.f), ECC_Visibility, Params)) {
		Loc = Hit.ImpactPoint + FVector(0.f, 0.f, 100.f);
	}

	OutLocation = Loc;
	OutRotation = FRotator(0.f, GetActorRotation().Yaw, 0.f); // face out into the hall
}

void APaintingPortal::OnTriggerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
									   int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) {
	if (bBusy) {
		return;
	}

	AEnter2DCharacter* Player = Cast<AEnter2DCharacter>(OtherActor);
	if (Player == nullptr) {
		return;
	}

	// Enter portals only work from the hall, exit portals only from inside a painting
	const bool bInPainting = (Player->DimensionMode == EDimensionMode::TwoD);
	if (bEntersPainting == bInPainting) {
		return;
	}

	// An enter frame needs a painting. An exit needs either a frame to return to or a fallback target.
	if (bEntersPainting && TargetPoint == nullptr) {
		return;
	}
	if (!bEntersPainting && TargetPoint == nullptr && !Player->ReturnPortal.IsValid()) {
		return;
	}

	APlayerController* PC = Cast<APlayerController>(Player->GetController());
	if (PC == nullptr) {
		return;
	}

	bBusy = true;
	PendingPlayer = Player;

	Player->DisableInput(PC);
	Player->GetCharacterMovement()->StopMovementImmediately();

	// Fade to black and hold, then teleport once fully black
	if (PC->PlayerCameraManager != nullptr) {
		PC->PlayerCameraManager->StartCameraFade(0.f, 1.f, FadeTime, FLinearColor::Black, false, true);
	}
	GetWorldTimerManager().SetTimer(FadeTimer, this, &APaintingPortal::DoTeleport, FadeTime, false);
}

void APaintingPortal::DoTeleport() {
	AEnter2DCharacter* Player = PendingPlayer.Get();
	if (Player == nullptr) {
		bBusy = false;
		return;
	}

	if (bEntersPainting) {
		if (TargetPoint == nullptr) {
			bBusy = false;
			return;
		}

		const FVector Dest = TargetPoint->GetActorLocation();
		const FRotator DestRot = TargetPoint->GetActorRotation();

		// Remember which frame we came through so the exit brings us back to the right place
		Player->ReturnPortal = this;

		// Teleport first, then lock to the plane through the landing point.
		// All paintings share the same plane normal so the sprite faces the camera.
		Player->SetActorLocationAndRotation(Dest, DestRot, false, nullptr, ETeleportType::TeleportPhysics);
		Player->EnterPaintingMode(Dest, FVector(0.f, -1.f, 0.f), Rules);
	} else {
		FVector Dest;
		FRotator DestRot;

		if (APaintingPortal* Back = Player->ReturnPortal.Get()) {
			Back->GetHallLanding(Dest, DestRot);
		} else if (TargetPoint != nullptr) {

			Dest = TargetPoint->GetActorLocation();
			DestRot = TargetPoint->GetActorRotation();
		} else {
			bBusy = false;
			return;
		}

		Player->ExitPaintingMode();
		Player->TeleportTo(Dest, DestRot);

		if (AController* Controller = Player->GetController()) {
			Controller->SetControlRotation(FRotator(0.f, DestRot.Yaw, 0.f));
		}
	}

	Player->GetCharacterMovement()->StopMovementImmediately();

	// Fade back in
	if (APlayerController* PC = Cast<APlayerController>(Player->GetController())) {
		if (PC->PlayerCameraManager != nullptr) {
			PC->PlayerCameraManager->StartCameraFade(1.f, 0.f, FadeTime, FLinearColor::Black, false, false);
		}
	}
	GetWorldTimerManager().SetTimer(FadeTimer, this, &APaintingPortal::FinishTransition, FadeTime, false);
}

void APaintingPortal::FinishTransition() {
	if (AEnter2DCharacter* Player = PendingPlayer.Get()) {
		if (APlayerController* PC = Cast<APlayerController>(Player->GetController())) {
			Player->EnableInput(PC);
		}
	}
	PendingPlayer.Reset();
	bBusy = false;
}

void APaintingPortal::ApplyContextToVariants(FName InPaintingId, FName Context) {
	for (TActorIterator<APaintingVariant> It(GetWorld()); It; ++It) {
		if (It->PaintingId == InPaintingId) {
			It->ApplyContext(Context);
		}
	}
}
