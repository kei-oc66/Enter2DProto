#include "PaintingPickup.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "PaperSpriteComponent.h"

APaintingPickup::APaintingPickup() {
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Mesh3D = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh3D"));
	Mesh3D->SetupAttachment(Root);
	Mesh3D->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Sprite2D = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("Sprite2D"));
	Sprite2D->SetupAttachment(Root);
	Sprite2D->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	PickupSphere = CreateDefaultSubobject<USphereComponent>(TEXT("PickupSphere"));
	PickupSphere->SetupAttachment(Root);
	PickupSphere->InitSphereRadius(120.f);
	PickupSphere->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
}

void APaintingPickup::BeginPlay() {
	Super::BeginPlay();

	// Until the player carries it, assume it is lying in the hall (3D).
	// For items placed inside a painting, call SetDimension(TwoD) from the level or Blueprint,
	// or just tick "Initially 2D" later if you want that as a property.
	SetDimension(bStartsIn2D ? EDimensionMode::TwoD : EDimensionMode::ThreeD);
}

void APaintingPickup::SetDimension(EDimensionMode Mode) {
	const bool b3D = (Mode == EDimensionMode::ThreeD);
	Mesh3D->SetHiddenInGame(!b3D);
	Sprite2D->SetHiddenInGame(b3D);
}

void APaintingPickup::OnPickedUp() {
	bHeld = true;
	PickupSphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APaintingPickup::OnDropped() {
	bHeld = false;
	PickupSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}
