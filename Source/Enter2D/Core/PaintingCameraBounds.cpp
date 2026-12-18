#include "PaintingCameraBounds.h"

#include "Components/BoxComponent.h"

APaintingCameraBounds::APaintingCameraBounds() {
	PrimaryActorTick.bCanEverTick = false;

	Box = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
	SetRootComponent(Box);
	Box->SetBoxExtent(FVector(1200.f, 300.f, 1200.f));
	Box->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Box->SetHiddenInGame(true);
	Box->ShapeColor = FColor::Cyan;
}

FBox APaintingCameraBounds::GetBox() const {
	return Box->Bounds.GetBox();
}
