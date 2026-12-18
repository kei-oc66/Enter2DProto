#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaintingCollectionDisplay.generated.h"

class UStaticMeshComponent;

UCLASS()
class APaintingCollectionDisplay : public AActor {
	GENERATED_BODY()

public:
	// --- VARIABLES ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display")
	FName CollectionId = FName("Gems");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Display", meta = (ClampMin = "1"))
	int32 SlotNumber = 1;

	// --- FUNCTIONS ---
	APaintingCollectionDisplay();

	UFUNCTION(BlueprintImplementableEvent, Category = "Display")
	void OnRevealed();

protected:
	// --- VARIABLES ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* Mesh;

	// --- FUNCTIONS ---
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnCollectionChanged(FName ChangedId, int32 NewCount);

private:
	// --- VARIABLES ---
	bool bShown = false;

	// --- FUNCTIONS ---
	void Evaluate(int32 Count);
};
