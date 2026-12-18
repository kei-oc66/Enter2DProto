#include "PaintingVariant.h"

APaintingVariant::APaintingVariant() {
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
}

void APaintingVariant::ApplyContext(FName Context) {
	const bool bActive = ActiveInContexts.IsEmpty() || ActiveInContexts.Contains(Context);

	for (AActor* Target : Targets) {
		if (Target != nullptr) {
			Target->SetActorHiddenInGame(!bActive);
			Target->SetActorEnableCollision(bActive);
		}
	}

	OnContextApplied(Context, bActive);
}
