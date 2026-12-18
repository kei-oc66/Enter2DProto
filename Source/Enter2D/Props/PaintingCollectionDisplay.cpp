#include "PaintingCollectionDisplay.h"

#include "CollectionSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/GameInstance.h"

APaintingCollectionDisplay::APaintingCollectionDisplay() {
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APaintingCollectionDisplay::BeginPlay() {
	Super::BeginPlay();

	// Start hidden
	SetActorHiddenInGame(true);

	UGameInstance* GameInstance = GetGameInstance();
	UCollectionSubsystem* Collection = GameInstance != nullptr ? GameInstance->GetSubsystem<UCollectionSubsystem>() : nullptr;
	if (Collection == nullptr) {
		return;
	}

	Collection->OnCollectionChanged.AddDynamic(this, &APaintingCollectionDisplay::OnCollectionChanged);
	Evaluate(Collection->GetCount(CollectionId));
}

void APaintingCollectionDisplay::OnCollectionChanged(FName ChangedId, int32 NewCount) {
	if (ChangedId == CollectionId) {
		Evaluate(NewCount);
	}
}

void APaintingCollectionDisplay::Evaluate(int32 Count) {
	if (bShown || Count < SlotNumber) {
		return;
	}

	bShown = true;
	SetActorHiddenInGame(false);
	OnRevealed();
}
