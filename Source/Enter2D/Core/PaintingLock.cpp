#include "PaintingLock.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Props/PaintingPickup.h"

APaintingLock::APaintingLock() {
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetupAttachment(Mesh);
	Trigger->SetBoxExtent(FVector(120.f, 120.f, 120.f));
	Trigger->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
}

bool APaintingLock::TryUseItem(APaintingPickup* Item) {
	if (bUnlocked || Item == nullptr || Item->ItemId != RequiredItemId) {
		return false;
	}

	bUnlocked = true;

	for (AActor* Actor : ActorsToOpen) {
		if (Actor != nullptr) {
			Actor->SetActorHiddenInGame(true);
			Actor->SetActorEnableCollision(false);
		}
	}

	OnUnlocked.Broadcast();
	return true;
}
