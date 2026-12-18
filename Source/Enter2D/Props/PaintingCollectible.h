#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enter2DCharacter.h"
#include "PaintingCollectible.generated.h"

class UPaperSpriteComponent;
class USphereComponent;
class ACharacter;

UCLASS()
class APaintingCollectible : public AActor {
	GENERATED_BODY()

public:
	// --- VARIABLES ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collectible")
	FName CollectionId = FName("Gems");

	/** Optional second counter this also adds to, e.g. "Gems" for a total across all gem types. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collectible")
	FName GroupId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collectible")
	int32 Amount = 1;

	/** Shown briefly on screen when collected, e.g. "Gems". Leave empty to show nothing. */
	UPROPERTY(EditAnywhere, Category = "Collectible")
	bool bShowMessage = true;

	/** Seconds the actor lives after collection, so Blueprint effects (sounds, particles) can play. */
	UPROPERTY(EditAnywhere, Category = "Collectible")
	float LingerTime = 1.0f;

	/** Hook for sounds, particles, healing, speed boosts... */
	UFUNCTION(BlueprintImplementableEvent, Category = "Collectible")
	void OnCollected(ACharacter* Collector, int32 NewCount);

	/** What picking this up does to the player. None = it is only a collectible. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Potion")
	EPotionEffect Effect = EPotionEffect::None;

	/** Seconds the effect lasts. For the shield, 0 means until it takes a hit. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Potion")
	float EffectDuration = 8.f;

	/** Multiplier for Speed and HighJump (1.5 = 50% more) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Potion")
	float EffectStrength = 1.5f;

	// --- FUNCTIONS ---
	APaintingCollectible();

protected:
	// --- VARIABLES ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UPaperSpriteComponent* Sprite;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* PickupSphere;

	// --- FUNCTIONS ---
	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
				   int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:
	// --- VARIABLES ---
	bool bCollected = false;

	// --- FUNCTIONS ---
};
