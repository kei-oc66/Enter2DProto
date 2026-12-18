#include "PaintingEnemy.h"

#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "PaperSpriteComponent.h"
#include "Enter2DCharacter.h"

APaintingEnemy::APaintingEnemy() {
	PrimaryActorTick.bCanEverTick = true;

	Body = CreateDefaultSubobject<UBoxComponent>(TEXT("Body"));
	SetRootComponent(Body);
	Body->SetBoxExtent(FVector(40.f, 100.f, 40.f));
	Body->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
	Body->OnComponentBeginOverlap.AddDynamic(this, &APaintingEnemy::OnOverlap);

	Sprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("Sprite"));
	Sprite->SetupAttachment(Body);
	Sprite->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APaintingEnemy::BeginPlay() {
	Super::BeginPlay();
	StartX = GetActorLocation().X;
	UpdateFacing();
}

void APaintingEnemy::Tick(float DeltaSeconds) {
	Super::Tick(DeltaSeconds);

	if (bDefeated) {
		return;
	}

	AddActorWorldOffset(FVector(Direction * Speed * DeltaSeconds, 0.f, 0.f));

	// Turn around at the ends of the patrol
	const float Offset = GetActorLocation().X - StartX;
	if (FMath::Abs(Offset) >= PatrolDistance) {
		Direction = (Offset > 0.f) ? -1.f : 1.f;
		UpdateFacing();
	}
}

void APaintingEnemy::UpdateFacing() {
	// The camera sees world +X on the left, so walking toward +X is walking left on screen
	float Sign = (Direction > 0.f) ? -1.f : 1.f;
	if (bInvertFacing) {
		Sign = -Sign;
	}

	FVector Scale = Sprite->GetRelativeScale3D();
	Scale.X = FMath::Abs(Scale.X) * Sign;
	Sprite->SetRelativeScale3D(Scale);
}

void APaintingEnemy::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) {
	if (bDefeated) {
		return;
	}

	AEnter2DCharacter* Player = Cast<AEnter2DCharacter>(OtherActor);
	if (Player == nullptr || Player->DimensionMode != EDimensionMode::TwoD) {
		return;
	}

	const float PlayerBottom = Player->GetActorLocation().Z - Player->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	const float EnemyTop = Body->Bounds.GetBox().Max.Z;
	const bool bFalling = Player->GetCharacterMovement()->Velocity.Z < 0.f;

	if (bFalling && PlayerBottom > EnemyTop - StompTolerance) {
		// Stomped
		bDefeated = true;
		Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Sprite->SetHiddenInGame(true);
		OnDefeated();
		SetLifeSpan(1.f);

		Player->LaunchCharacter(FVector(0.f, 0.f, StompBounce), false, true);
	} else {
		Player->Die();
	}
}
