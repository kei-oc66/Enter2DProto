#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaintingHazard.generated.h"

class UBoxComponent;
class UPaperSpriteComponent;

UCLASS()
class APaintingHazard : public AActor {
	GENERATED_BODY()

public:
	// --- VARIABLES ---
	/** Tick for kill zones under the level, so a shield can't leave you falling forever */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hazard")
	bool bBypassShield = false;
	// --- FUNCTIOND ---
	APaintingHazard();

protected:
	// --- VARIABLES ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* Trigger;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UPaperSpriteComponent* Sprite;

	// --- FUNCTIOND ---
	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
				   int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
