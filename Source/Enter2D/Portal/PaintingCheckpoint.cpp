#include "PaintingCheckpoint.h"

#include "Components/BoxComponent.h"
#include "PaperSpriteComponent.h"
#include "Enter2DCharacter.h"

APaintingCheckpoint::APaintingCheckpoint() {
	PrimaryActorTick.bCanEverTick = false;

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	SetRootComponent(Trigger);
	Trigger->SetBoxExtent(FVector(60.f, 100.f, 100.f));
	Trigger->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &APaintingCheckpoint::OnOverlap);

	Sprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("Sprite"));
	Sprite->SetupAttachment(Trigger);
	Sprite->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APaintingCheckpoint::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) {
	AEnter2DCharacter* Player = Cast<AEnter2DCharacter>(OtherActor);
	if (Player == nullptr || Player->DimensionMode != EDimensionMode::TwoD) {
		return;
	}

	Player->SetCheckpoint(GetActorLocation() + RespawnOffset);

	if (!bActivated) {
		bActivated = true;
		OnActivated();
	}
}
