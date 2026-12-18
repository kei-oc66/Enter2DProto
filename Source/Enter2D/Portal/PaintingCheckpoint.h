#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaintingCheckpoint.generated.h"

class UBoxComponent;
class UPaperSpriteComponent;

UCLASS()
class APaintingCheckpoint : public AActor {
	GENERATED_BODY()

public:
	// --- VARIABLES ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Checkpoint")
	FVector RespawnOffset = FVector(0.f, 0.f, 100.f);

	// --- FUNCTIONS ---
	APaintingCheckpoint();

	UFUNCTION(BlueprintImplementableEvent, Category = "Checkpoint")
	void OnActivated();

protected:
	// --- VARIABLES ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* Trigger;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UPaperSpriteComponent* Sprite;

	// --- FUNCTIONS ---
	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
				   int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:
	// --- VARIABLES ---
	bool bActivated = false;
};
