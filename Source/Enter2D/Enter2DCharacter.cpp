#include "Enter2DCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "PaperSprite.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "PaperSpriteComponent.h"
#include "UI/DialogueWidget.h"
#include "Props/PaintingPickup.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Engine/Engine.h"
#include "Core/PaintingLock.h"
#include "Enter2D.h"
#include "Core/PaintingRules.h"
#include "Materials/MaterialInterface.h"
#include "NPC/PaintingNPC.h"
#include "UI/InteractPromptWidget.h"
#include "Blueprint/UserWidget.h"
#include "Core/PaintingCameraBounds.h"
#include "Engine/GameViewportClient.h"
#include "TimerManager.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/PlayerController.h"

AEnter2DCharacter::AEnter2DCharacter() {
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// 2D sprite, only visible inside paintings
	Sprite2D = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("Sprite2D"));
	Sprite2D->SetupAttachment(GetCapsuleComponent());
	Sprite2D->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Sprite2D->SetHiddenInGame(true);

	CarrySlot = CreateDefaultSubobject<USceneComponent>(TEXT("CarrySlot"));
	CarrySlot->SetupAttachment(RootComponent);
	CarrySlot->SetRelativeLocation(FVector(0.f, 0.f, 130.f));
	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character)
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

void AEnter2DCharacter::BeginPlay() {
	Super::BeginPlay();

	if (PromptWidgetClass != nullptr) {
		if (APlayerController* PC = Cast<APlayerController>(GetController())) {
			if (PC->IsLocalController()) {
				if (UUserWidget* Widget = CreateWidget<UUserWidget>(PC, PromptWidgetClass)) {
					Widget->AddToViewport();
				}
			}
			if (DialogueWidgetClass != nullptr) {
				DialogueWidget = CreateWidget<UDialogueWidget>(PC, DialogueWidgetClass);
				if (DialogueWidget != nullptr) {
					DialogueWidget->AddToViewport(10); // on top of the interaction prompt
					DialogueWidget->HideDialogue();
				}
			}
		}
	}
}

void AEnter2DCharacter::Tick(float DeltaSeconds) {
	Super::Tick(DeltaSeconds);

	// Give normal air braking back when the wall jump lock ends (or if we left the painting)
	if (bBrakingOverridden && (GetWorld()->GetTimeSeconds() >= WallJumpLockUntil || DimensionMode != EDimensionMode::TwoD)) {
		GetCharacterMovement()->BrakingDecelerationFalling = SavedBrakingFalling;
		bBrakingOverridden = false;
	}

	if (DimensionMode != EDimensionMode::TwoD) {
		bWallSliding = false;
		return;
	}

	UpdateWallSlide();

	if (CameraBounds.IsValid()) {
		UpdateClampedCamera();
	}
}

void AEnter2DCharacter::UpdateClampedCamera() {
	const APaintingCameraBounds* Bounds = CameraBounds.Get();
	if (Bounds == nullptr || GEngine == nullptr || GEngine->GameViewport == nullptr) {
		return;
	}

	// How much of the painting the camera sees at the player's distance
	FVector2D ViewSize;
	GEngine->GameViewport->GetViewportSize(ViewSize);
	const float Aspect = ViewSize.X / FMath::Max(ViewSize.Y, 1.f);
	const float HalfWidth = CameraBoom->TargetArmLength * FMath::Tan(FMath::DegreesToRadians(FollowCamera->FieldOfView * 0.5f));
	const float HalfHeight = HalfWidth / Aspect;

	const FBox Box = Bounds->GetBox();
	const FVector P = GetActorLocation();

	// Keep the camera's edges inside the box. If the box is smaller than the view, center on it.
	auto ClampAxis = [](float Value, float Min, float Max, float Half) {
		if (Max - Min <= 2.f * Half) {
			return (Min + Max) * 0.5f;
		}
		return FMath::Clamp(Value, Min + Half, Max - Half);
	};

	CameraBoom->SetWorldLocation(FVector(
		ClampAxis(P.X, Box.Min.X, Box.Max.X, HalfWidth),
		P.Y,
		ClampAxis(P.Z, Box.Min.Z, Box.Max.Z, HalfHeight)));
}

void AEnter2DCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) {
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {

		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AEnter2DCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AEnter2DCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AEnter2DCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AEnter2DCharacter::Look);

		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &AEnter2DCharacter::Interact);

		EnhancedInputComponent->BindAction(RehangAction, ETriggerEvent::Started, this, &AEnter2DCharacter::Rehang);
	} else {
		UE_LOG(LogEnter2D, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AEnter2DCharacter::Move(const FInputActionValue& Value) {
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void AEnter2DCharacter::Look(const FInputActionValue& Value) {
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AEnter2DCharacter::DoMove(float Right, float Forward) {
	if (GetController() == nullptr) {
		return;
	}

	// No walking away mid-conversation
	if (ActiveNPC.IsValid()) {
		return;
	}

	if (DimensionMode == EDimensionMode::TwoD) {
		// Screen-right for a camera looking along -Normal is Normal x Up
		const FVector PlaneRight = FVector::CrossProduct(PaintingPlaneNormal, FVector::UpVector).GetSafeNormal();

		// Ignore steering for a moment after a wall jump so the kick isn't cancelled
		if (GetWorld()->GetTimeSeconds() >= WallJumpLockUntil) {
			AddMovementInput(PlaneRight, Right);

			// Flip the sprite instead of rotating the capsule
			if (!FMath::IsNearlyZero(Right)) {
				FVector Scale = Sprite2D->GetRelativeScale3D();
				Scale.X = FMath::Abs(Scale.X) * (Right > 0.f ? 1.f : -1.f);
				Sprite2D->SetRelativeScale3D(Scale);
			}
		}
		return;
	}

	// find out which way is forward
	const FRotator Rotation = GetController()->GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);

	// get forward vector
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

	// get right vector
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	// add movement
	AddMovementInput(ForwardDirection, Forward);
	AddMovementInput(RightDirection, Right);
}

void AEnter2DCharacter::DoLook(float Yaw, float Pitch) {
	if (GetController() != nullptr) {
		// camera is locked inside paintings
		if (DimensionMode == EDimensionMode::TwoD) {
			return;
		}

		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AEnter2DCharacter::DoJumpStart() {
	// Clinging to a wall: kick off it instead of a normal jump
	if (DimensionMode == EDimensionMode::TwoD && bWallSliding) {
		WallJump();
		return;
	}
	Jump();
}

void AEnter2DCharacter::DoJumpEnd() {
	// signal the character to stop jumping
	StopJumping();
}

void AEnter2DCharacter::EnterPaintingMode(const FVector& PlaneOrigin, const FVector& PlaneNormal, const UPaintingRules* Rules) {
	if (DimensionMode == EDimensionMode::TwoD) {
		return;
	}

	ClearPotionEffects();

	// Save 3D state so ExitPaintingMode can restore it
	if (GetController() != nullptr) {
		OriginalControlRotation = GetController()->GetControlRotation();
	}
	bOriginalOrientRotationToMovement = GetCharacterMovement()->bOrientRotationToMovement;
	OriginalCameraArmLength = CameraBoom->TargetArmLength;

	DimensionMode = EDimensionMode::TwoD;
	PaintingPlaneNormal = PlaneNormal.GetSafeNormal();

	CheckpointLocation = PlaneOrigin;
	bDead = false;

	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	MoveComp->bOrientRotationToMovement = false;
	MoveComp->SetPlaneConstraintNormal(PaintingPlaneNormal);
	MoveComp->SetPlaneConstraintOrigin(PlaneOrigin);
	MoveComp->SetPlaneConstraintEnabled(true);

	// Rotate the capsule so the sprite's local +X points at screen-right.
	// Scale.X flipping in DoMove then handles facing left/right.
	const FVector PlaneRight = FVector::CrossProduct(PaintingPlaneNormal, FVector::UpVector).GetSafeNormal();
	SetActorRotation(FRotator(0.f, PlaneRight.Rotation().Yaw, 0.f));
	MoveComp->SnapUpdatedComponentToPlane();

	// Save normal movement values so ExitPaintingMode can restore them
	OriginalGravityScale = MoveComp->GravityScale;
	OriginalJumpZVelocity = MoveComp->JumpZVelocity;
	OriginalMaxWalkSpeed = MoveComp->MaxWalkSpeed;
	OriginalAirControl = MoveComp->AirControl;

	float ArmLength = PaintingArmLength;
	if (Rules != nullptr) {
		MoveComp->GravityScale = Rules->GravityScale;
		MoveComp->JumpZVelocity = Rules->JumpZVelocity;
		MoveComp->MaxWalkSpeed = Rules->MaxWalkSpeed;
		MoveComp->AirControl = Rules->AirControl;

		if (Rules->CameraDistance > 0.f) {
			ArmLength = Rules->CameraDistance;
		}

		if (Rules->PostProcessMaterial != nullptr) {
			ActivePostProcess = Rules->PostProcessMaterial;
			FollowCamera->PostProcessSettings.AddBlendable(ActivePostProcess, 1.f);
			FollowCamera->PostProcessBlendWeight = 1.f;
		}
	}

	GetMesh()->SetVisibility(false);
	Sprite2D->SetHiddenInGame(false);

	// Fixed side-on camera. The boom points backward from its forward vector,
	// so its forward must be -Normal to put the camera on the +Normal side.
	CameraBoom->bUsePawnControlRotation = false;
	CameraBoom->SetUsingAbsoluteRotation(true);
	CameraBoom->SetWorldRotation((-PaintingPlaneNormal).Rotation());
	CameraBoom->TargetArmLength = ArmLength;
	CameraBoom->bDoCollisionTest = false;

	// Use the camera bounds that contain the landing point, if the painting has any
	CameraBounds = nullptr;
	for (TActorIterator<APaintingCameraBounds> It(GetWorld()); It; ++It) {
		if (It->GetBox().IsInside(PlaneOrigin)) {
			CameraBounds = *It;
			break;
		}
	}
	if (CameraBounds.IsValid()) {
		CameraBoom->SetUsingAbsoluteLocation(true);
		UpdateClampedCamera();
	}

	if (HeldItem != nullptr) {
		HeldItem->SetDimension(DimensionMode);
	}
}

void AEnter2DCharacter::ExitPaintingMode() {
	if (DimensionMode == EDimensionMode::ThreeD) {
		return;
	}

	// Undo potion multipliers before the original movement values are restored
	ClearPotionEffects();

	DimensionMode = EDimensionMode::ThreeD;

	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	MoveComp->SetPlaneConstraintEnabled(false);
	MoveComp->GravityScale = OriginalGravityScale;
	MoveComp->JumpZVelocity = OriginalJumpZVelocity;
	MoveComp->MaxWalkSpeed = OriginalMaxWalkSpeed;
	MoveComp->AirControl = OriginalAirControl;

	if (ActivePostProcess != nullptr) {
		FollowCamera->PostProcessSettings.RemoveBlendable(ActivePostProcess);
		FollowCamera->PostProcessBlendWeight = 0.f;
		ActivePostProcess = nullptr;
	}

	MoveComp->bOrientRotationToMovement = bOriginalOrientRotationToMovement;

	GetMesh()->SetVisibility(true);
	Sprite2D->SetHiddenInGame(true);

	CameraBoom->SetUsingAbsoluteRotation(false);
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->TargetArmLength = OriginalCameraArmLength;
	CameraBoom->bDoCollisionTest = true;

	CameraBounds.Reset();
	CameraBoom->SetUsingAbsoluteLocation(false);
	CameraBoom->SetRelativeLocation(FVector::ZeroVector);

	if (GetController() != nullptr) {
		GetController()->SetControlRotation(OriginalControlRotation);
	}

	if (HeldItem != nullptr) {
		HeldItem->SetDimension(DimensionMode);
	}
}

void AEnter2DCharacter::Test2D() {
	EnterPaintingMode(GetActorLocation(), FVector(0.f, -1.f, 0.f));
}

void AEnter2DCharacter::Test3D() {
	ExitPaintingMode();
}

void AEnter2DCharacter::Interact(const FInputActionValue& Value) {
	// Already talking: move to the next line (or close the conversation)
	if (ActiveNPC.IsValid()) {
		if (ActiveNPC->Advance()) {
			ActiveNPC.Reset();
		}
		return;
	}

	// Standing next to an NPC: start talking
	{
		TArray<AActor*> NPCs;
		GetOverlappingActors(NPCs, APaintingNPC::StaticClass());
		for (AActor* Actor : NPCs) {
			if (APaintingNPC* NPC = Cast<APaintingNPC>(Actor)) {
				if (NPC->StartDialogue(this)) {
					ActiveNPC = NPC;
					return;
				}
			}
		}
	}

	// Drop what we're holding
	if (HeldItem != nullptr) {

		TArray<AActor*> Locks;
		GetOverlappingActors(Locks, APaintingLock::StaticClass());
		for (AActor* Actor : Locks) {
			if (APaintingLock* Lock = Cast<APaintingLock>(Actor)) {
				if (Lock->TryUseItem(HeldItem)) {
					HeldItem->Destroy();
					HeldItem = nullptr;
					return;
				}
			}
		}

		HeldItem->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

		// Put it on the floor in front of us (in 2D, on the same plane at our feet)
		FVector DropLoc = GetActorLocation();
		if (DimensionMode == EDimensionMode::ThreeD) {
			DropLoc += GetActorForwardVector() * 80.f;
		}

		FHitResult Hit;
		FCollisionQueryParams Params(SCENE_QUERY_STAT(DropTrace), false, this);
		Params.AddIgnoredActor(HeldItem);
		if (GetWorld()->LineTraceSingleByChannel(Hit, DropLoc, DropLoc - FVector(0.f, 0.f, 500.f), ECC_Visibility, Params)) {
			DropLoc = Hit.ImpactPoint;
		} else {
			DropLoc.Z -= GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
		}

		HeldItem->SetActorLocationAndRotation(DropLoc, FRotator::ZeroRotator);
		HeldItem->OnDropped();
		HeldItem = nullptr;
		return;
	}

	// Otherwise pick up the closest item that overlaps us
	TArray<AActor*> Overlapping;
	GetOverlappingActors(Overlapping, APaintingPickup::StaticClass());

	APaintingPickup* Closest = nullptr;
	float ClosestDist = TNumericLimits<float>::Max();
	for (AActor* Actor : Overlapping) {
		APaintingPickup* Item = Cast<APaintingPickup>(Actor);
		if (Item == nullptr || Item->IsHeld()) {
			continue;
		}
		const float Dist = FVector::DistSquared(Item->GetActorLocation(), GetActorLocation());
		if (Dist < ClosestDist) {
			ClosestDist = Dist;
			Closest = Item;
		}
	}

	if (Closest != nullptr) {
		Closest->OnPickedUp();
		Closest->AttachToComponent(CarrySlot, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
		Closest->SetDimension(DimensionMode);
		HeldItem = Closest;
	}
}

void AEnter2DCharacter::Rehang(const FInputActionValue& Value) {
	// Only in the hall
	if (DimensionMode != EDimensionMode::ThreeD) {
		return;
	}

	// Closest frame in range. Empty-handed we need a frame with a painting; holding one, any frame will do.
	APaintingPortal* Closest = nullptr;
	float ClosestDist = FMath::Square(RehangRange);
	for (TActorIterator<APaintingPortal> It(GetWorld()); It; ++It) {
		APaintingPortal* Portal = *It;
		if (!Portal->IsEnterPortal()) {
			continue;
		}
		if (!bHoldingPainting && !Portal->HasPainting()) {
			continue;
		}
		const float Dist = FVector::DistSquared(Portal->GetActorLocation(), GetActorLocation());
		if (Dist < ClosestDist) {
			ClosestDist = Dist;
			Closest = Portal;
		}
	}

	if (Closest == nullptr) {
		return;
	}

	if (!bHoldingPainting) {
		// Take the painting off the wall
		if (Closest->TakePainting(HeldPainting)) {
			bHoldingPainting = true;
			GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, TEXT("Took painting"));
		}
		return;
	}

	// Holding a painting: hang it here, swapping if the frame is occupied
	FPaintingContent Old;
	const bool bHadOld = Closest->HasPainting();
	if (bHadOld && !Closest->TakePainting(Old)) {
		return; // frame busy right now
	}

	if (Closest->HangPainting(HeldPainting)) {
		if (bHadOld) {
			HeldPainting = Old; // keep holding the one that was on the wall
		} else {
			HeldPainting = FPaintingContent();
			bHoldingPainting = false;
		}
		GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, TEXT("Hung painting"));
	}
}

FText AEnter2DCharacter::GetInteractPrompt() const {
	TArray<FString> Lines;
	TArray<AActor*> Overlapping;

	// F: talking, using, dropping or picking up, in the same order Interact() decides
	if (ActiveNPC.IsValid()) {
		if (DialogueWidget == nullptr) {
			Lines.Add(TEXT("[F] Continue"));
		}
	} else {
		GetOverlappingActors(Overlapping, APaintingNPC::StaticClass());
		if (Overlapping.Num() > 0) {
			Lines.Add(TEXT("[F] Talk"));
		} else if (HeldItem != nullptr) {
			bool bCanUse = false;
			Overlapping.Reset();
			GetOverlappingActors(Overlapping, APaintingLock::StaticClass());
			for (AActor* Actor : Overlapping) {
				const APaintingLock* Lock = Cast<APaintingLock>(Actor);
				if (Lock != nullptr && !Lock->bUnlocked && Lock->RequiredItemId == HeldItem->ItemId) {
					bCanUse = true;
					break;
				}
			}
			Lines.Add(bCanUse ? TEXT("[F] Use item") : TEXT("[F] Drop"));
		} else {
			Overlapping.Reset();
			GetOverlappingActors(Overlapping, APaintingPickup::StaticClass());
			for (AActor* Actor : Overlapping) {
				const APaintingPickup* Item = Cast<APaintingPickup>(Actor);
				if (Item != nullptr && !Item->IsHeld()) {
					Lines.Add(TEXT("[F] Pick up"));
					break;
				}
			}
		}
	}

	// G: rehanging paintings, only in the hall and not while talking
	if (DimensionMode == EDimensionMode::ThreeD && !ActiveNPC.IsValid()) {
		const float RangeSq = FMath::Square(RehangRange);
		for (TActorIterator<APaintingPortal> It(GetWorld()); It; ++It) {
			const APaintingPortal* Portal = *It;
			if (!Portal->IsEnterPortal()) {
				continue;
			}
			if (!bHoldingPainting && !Portal->HasPainting()) {
				continue;
			}
			if (FVector::DistSquared(Portal->GetActorLocation(), GetActorLocation()) < RangeSq) {
				Lines.Add(bHoldingPainting ? TEXT("[G] Hang painting") : TEXT("[G] Take painting"));
				break;
			}
		}
	}

	return FText::FromString(FString::Join(Lines, TEXT("\n")));
}

void AEnter2DCharacter::UpdateWallSlide() {
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	bWallSliding = false;

	// Only while falling, and not right after a wall jump
	if (!MoveComp->IsFalling() || MoveComp->Velocity.Z > 0.f || GetWorld()->GetTimeSeconds() < NoWallGrabUntil) {
		return;
	}

	// You have to be pushing toward the wall
	const FVector PlaneRight = FVector::CrossProduct(PaintingPlaneNormal, FVector::UpVector).GetSafeNormal();
	const float Pressing = FVector::DotProduct(MoveComp->GetLastInputVector(), PlaneRight);
	if (FMath::Abs(Pressing) < 0.3f) {
		return;
	}

	const float Side = (Pressing > 0.f) ? 1.f : -1.f;
	const float Radius = GetCapsuleComponent()->GetScaledCapsuleRadius();
	const FVector Start = GetActorLocation();
	const FVector End = Start + PlaneRight * Side * (Radius + WallCheckDistance);

	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(WallCheck), false, this);
	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params) && FMath::Abs(Hit.ImpactNormal.Z) < 0.3f) { // a wall, not a floor or ceiling
		bWallSliding = true;
		WallSide = Side;
		MoveComp->Velocity.Z = FMath::Max(MoveComp->Velocity.Z, -WallSlideSpeed);
	}
}

void AEnter2DCharacter::WallJump() {
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();

	const FVector PlaneRight = FVector::CrossProduct(PaintingPlaneNormal, FVector::UpVector).GetSafeNormal();
	const FVector Away = PlaneRight * -WallSide;

	LaunchCharacter(Away * WallJumpHorizontalSpeed + FVector(0.f, 0.f, MoveComp->JumpZVelocity * WallJumpVerticalScale), true, true);

	bWallSliding = false;
	const float Now = GetWorld()->GetTimeSeconds();
	NoWallGrabUntil = Now + WallRegrabDelay;
	WallJumpLockUntil = Now + WallJumpLockTime;

	// Stop the sideways kick being braked away while the lock lasts
	if (!bBrakingOverridden) {
		SavedBrakingFalling = MoveComp->BrakingDecelerationFalling;
		bBrakingOverridden = true;
	}
	MoveComp->BrakingDecelerationFalling = 0.f;

	// Face away from the wall
	FVector Scale = Sprite2D->GetRelativeScale3D();
	Scale.X = FMath::Abs(Scale.X) * ((-WallSide) > 0.f ? 1.f : -1.f);
	Sprite2D->SetRelativeScale3D(Scale);
}

void AEnter2DCharacter::Die(bool bBypassShield) {
	if (bDead || DimensionMode != EDimensionMode::TwoD) {
		return;
	}

	// Brief protection after a shield breaks
	const float Now = GetWorld()->GetTimeSeconds();
	if (Now < InvulnerableUntil) {
		return;
	}

	// A shield soaks up one hit
	if (bHasShield && !bBypassShield) {
		EndShield();
		InvulnerableUntil = Now + 1.f;
		return;
	}

	bDead = true;
	// ... the rest stays exactly as before (wall slide reset, fade, timer)
	bWallSliding = false;
	GetCharacterMovement()->StopMovementImmediately();

	if (APlayerController* PC = Cast<APlayerController>(GetController())) {
		DisableInput(PC);
		if (PC->PlayerCameraManager != nullptr) {
			PC->PlayerCameraManager->StartCameraFade(0.f, 1.f, RespawnFadeTime, FLinearColor::Black, false, true);
		}
	}

	GetWorldTimerManager().SetTimer(RespawnTimer, this, &AEnter2DCharacter::Respawn, RespawnFadeTime, false);
}

void AEnter2DCharacter::Respawn() {
	SetActorLocation(CheckpointLocation, false, nullptr, ETeleportType::TeleportPhysics);
	GetCharacterMovement()->StopMovementImmediately();

	if (APlayerController* PC = Cast<APlayerController>(GetController())) {
		if (PC->PlayerCameraManager != nullptr) {
			PC->PlayerCameraManager->StartCameraFade(1.f, 0.f, RespawnFadeTime, FLinearColor::Black, false, false);
		}
		EnableInput(PC);
	}

	bDead = false;
}

void AEnter2DCharacter::ShowDialogueLine(const FText& Speaker, const FText& Line, bool bLast) {
	if (DialogueWidget != nullptr) {
		DialogueWidget->ShowLine(Speaker, Line, bLast);
	}
}

void AEnter2DCharacter::HideDialogue() {
	if (DialogueWidget != nullptr) {
		DialogueWidget->HideDialogue();
	}
}

void AEnter2DCharacter::ApplyPotion(EPotionEffect Effect, float Duration, float Strength) {
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();

	switch (Effect) {
	case EPotionEffect::Speed:
		EndSpeedBoost(); // restart cleanly if one is already running
		SpeedFactor = FMath::Max(Strength, 0.1f);
		MoveComp->MaxWalkSpeed *= SpeedFactor;
		if (Duration > 0.f) {
			GetWorldTimerManager().SetTimer(SpeedTimer, this, &AEnter2DCharacter::EndSpeedBoost, Duration, false);
		}
		break;

	case EPotionEffect::HighJump:
		EndJumpBoost();
		JumpFactor = FMath::Max(Strength, 0.1f);
		MoveComp->JumpZVelocity *= JumpFactor;
		if (Duration > 0.f) {
			GetWorldTimerManager().SetTimer(JumpTimer, this, &AEnter2DCharacter::EndJumpBoost, Duration, false);
		}
		break;

	case EPotionEffect::Shield:
		bHasShield = true;
		Sprite2D->SetSpriteColor(FLinearColor(0.6f, 0.8f, 1.f)); // blue tint while shielded
		if (Duration > 0.f) {
			GetWorldTimerManager().SetTimer(ShieldTimer, this, &AEnter2DCharacter::EndShield, Duration, false);
		}
		break;

	default:
		break;
	}
}

void AEnter2DCharacter::EndSpeedBoost() {
	GetWorldTimerManager().ClearTimer(SpeedTimer);
	if (!FMath::IsNearlyEqual(SpeedFactor, 1.f)) {
		GetCharacterMovement()->MaxWalkSpeed /= SpeedFactor;
		SpeedFactor = 1.f;
	}
}

void AEnter2DCharacter::EndJumpBoost() {
	GetWorldTimerManager().ClearTimer(JumpTimer);
	if (!FMath::IsNearlyEqual(JumpFactor, 1.f)) {
		GetCharacterMovement()->JumpZVelocity /= JumpFactor;
		JumpFactor = 1.f;
	}
}

void AEnter2DCharacter::EndShield() {
	GetWorldTimerManager().ClearTimer(ShieldTimer);
	bHasShield = false;
	Sprite2D->SetSpriteColor(FLinearColor::White);
}

void AEnter2DCharacter::ClearPotionEffects() {
	EndSpeedBoost();
	EndJumpBoost();
	EndShield();
}
