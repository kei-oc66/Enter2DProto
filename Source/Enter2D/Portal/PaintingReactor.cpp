#include "PaintingReactor.h"
#include "PaintingPortal.h"

APaintingReactor::APaintingReactor() {
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
}

void APaintingReactor::BeginPlay() {
	Super::BeginPlay();

	if (WatchedFrame != nullptr) {
		WatchedFrame->OnPaintingChanged.AddDynamic(this, &APaintingReactor::OnFrameChanged);
	}
	Evaluate();
}

void APaintingReactor::OnFrameChanged(FName NewPaintingId) {
	Evaluate();
}

void APaintingReactor::Evaluate() {
	bool bNowActive = false;

	if (WatchedFrame != nullptr && WatchedFrame->HasPainting()) {
		bNowActive = RequiredPaintingId.IsNone() || WatchedFrame->GetPaintingId() == RequiredPaintingId;
	}

	bActive = bNowActive;

	for (AActor* Target : Targets) {
		if (Target != nullptr) {
			Target->SetActorHiddenInGame(!bActive);
			Target->SetActorEnableCollision(bActive);
		}
	}

	OnReactorChanged(bActive);
}
