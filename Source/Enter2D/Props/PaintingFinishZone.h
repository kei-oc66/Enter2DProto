#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaintingFinishZone.generated.h"

class UBoxComponent;
class ACharacter;

UCLASS()
class APaintingFinishZone : public AActor {
	GENERATED_BODY()

public:
	// --- VARIABLES ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Finish")
	FText FinishMessage = FText::FromString(TEXT("You finished the game!"));

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Finish")
	FName LevelToOpen = NAME_None;

	UPROPERTY(EditAnywhere, Category = "Finish")
	float OpenLevelDelay = 3.f;

	// --- FUNCTIONS ---
	APaintingFinishZone();

	UFUNCTION(BlueprintImplementableEvent, Category = "Finish")
	void OnGameFinished(ACharacter* Player);

protected:
	// --- VARIABLES ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* Trigger;

	// --- FUNCTIONS ---
	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
				   int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void OpenNextLevel();

private:
	// --- VARIABLES ---
	bool bFinished = false;
	FTimerHandle LevelTimer;

	// --- FUNCTIONS ---
};
