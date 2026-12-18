#include "PaintingHazard.h"

#include "Components/BoxComponent.h"
#include "PaperSpriteComponent.h"
#include "Enter2DCharacter.h"

APaintingHazard::APaintingHazard() {
	PrimaryActorTick.bCanEverTick = false;

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	SetRootComponent(Trigger);
	Trigger->SetBoxExtent(FVector(48.f, 100.f, 24.f));
	Trigger->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &APaintingHazard::OnOverlap);

	Sprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("Sprite"));
	Sprite->SetupAttachment(Trigger);
	Sprite->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APaintingHazard::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
								int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) {
	if (AEnter2DCharacter* Player = Cast<AEnter2DCharacter>(OtherActor)) {
		Player->Die(bBypassShield);
	}
}
