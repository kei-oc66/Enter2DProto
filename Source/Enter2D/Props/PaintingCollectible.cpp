#include "PaintingCollectible.h"

#include "CollectionSubsystem.h"
#include "Components/SphereComponent.h"
#include "Enter2DCharacter.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "GameFramework/Character.h"
#include "PaperSpriteComponent.h"

APaintingCollectible::APaintingCollectible() {
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Sprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("Sprite"));
	Sprite->SetupAttachment(Root);
	Sprite->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	PickupSphere = CreateDefaultSubobject<USphereComponent>(TEXT("PickupSphere"));
	PickupSphere->SetupAttachment(Root);
	PickupSphere->InitSphereRadius(80.f);
	PickupSphere->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
	PickupSphere->OnComponentBeginOverlap.AddDynamic(this, &APaintingCollectible::OnOverlap);
}

void APaintingCollectible::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
									 int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) {
	if (bCollected) {
		return;
	}

	ACharacter* Character = Cast<ACharacter>(OtherActor);
	if (Character == nullptr || !Character->IsPlayerControlled()) {
		return;
	}

	UGameInstance* GameInstance = GetGameInstance();
	UCollectionSubsystem* Collection = GameInstance != nullptr ? GameInstance->GetSubsystem<UCollectionSubsystem>() : nullptr;
	if (Collection == nullptr) {
		return;
	}

	bCollected = true;

	// Count it (potions can leave the Collection Id as None to skip this)
	int32 NewCount = 0;
	if (!CollectionId.IsNone()) {
		NewCount = Collection->AddToCollection(CollectionId, Amount);
		if (!GroupId.IsNone()) {
			Collection->AddToCollection(GroupId, Amount);
		}
	}

	// Potion effect
	if (Effect != EPotionEffect::None) {
		if (AEnter2DCharacter* Player = Cast<AEnter2DCharacter>(Character)) {
			Player->ApplyPotion(Effect, EffectDuration, EffectStrength);
		}
	}

	if (bShowMessage && GEngine != nullptr && !CollectionId.IsNone()) {
		GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Cyan,
										 FString::Printf(TEXT("%s: %d"), *CollectionId.ToString(), NewCount));
	}

	OnCollected(Character, NewCount);

	// Disappear now, but linger briefly so Blueprint effects can finish
	Sprite->SetHiddenInGame(true);
	SetActorEnableCollision(false);
	SetLifeSpan(FMath::Max(LingerTime, 0.05f));
}
