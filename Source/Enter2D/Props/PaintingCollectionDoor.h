#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaintingCollectionDoor.generated.h"

UCLASS()
class APaintingCollectionDoor : public AActor {
	GENERATED_BODY()

public:
	// --- VARIABLES ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	FName CollectionId = FName("Gems");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	int32 RequiredCount = 5;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Door")
	TArray<AActor*> Targets;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	bool bRevealInstead = false;

	UPROPERTY(BlueprintReadOnly, Category = "Door")
	bool bOpen = false;

	// --- FUNCTIONS ---
	APaintingCollectionDoor();

	UFUNCTION(BlueprintImplementableEvent, Category = "Door")
	void OnOpened();

protected:
	// --- VARIABLES ---

	// --- FUNCTIONS ---
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnCollectionChanged(FName ChangedId, int32 NewCount);

private:
	// --- VARIABLES ---

	// --- FUNCTIONS ---
	void Evaluate(int32 Count);

	void ApplyTargets(bool bShown);
};
