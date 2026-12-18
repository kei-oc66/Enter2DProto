#include "PaintingCollectionDoor.h"

#include "CollectionSubsystem.h"
#include "Engine/GameInstance.h"

APaintingCollectionDoor::APaintingCollectionDoor() {
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
}

void APaintingCollectionDoor::BeginPlay() {
	Super::BeginPlay();

	if (bRevealInstead) {
		ApplyTargets(false);
	}

	UGameInstance* GameInstance = GetGameInstance();
	UCollectionSubsystem* Collection = GameInstance != nullptr ? GameInstance->GetSubsystem<UCollectionSubsystem>() : nullptr;
	if (Collection == nullptr) {
		return;
	}

	Collection->OnCollectionChanged.AddDynamic(this, &APaintingCollectionDoor::OnCollectionChanged);
	Evaluate(Collection->GetCount(CollectionId));
}
void APaintingCollectionDoor::OnCollectionChanged(FName ChangedId, int32 NewCount) {
	if (ChangedId == CollectionId) {
		Evaluate(NewCount);
	}
}

void APaintingCollectionDoor::Evaluate(int32 Count) {
	if (bOpen || Count < RequiredCount) {
		return;
	}

	bOpen = true;

	ApplyTargets(bRevealInstead);

	OnOpened();
}

void APaintingCollectionDoor::ApplyTargets(bool bShown) {
	for (AActor* Target : Targets) {
		if (Target != nullptr) {
			Target->SetActorHiddenInGame(!bShown);
			Target->SetActorEnableCollision(bShown);
		}
	}
}
