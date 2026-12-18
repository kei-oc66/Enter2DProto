#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaintingCameraBounds.generated.h"

class UBoxComponent;

UCLASS()
class APaintingCameraBounds : public AActor {
	GENERATED_BODY()

public:
	// --- VARIABLES ---

	// --- FUNCTIONS ---
	APaintingCameraBounds();

	FBox GetBox() const;

protected:
	// --- VARIABLES ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* Box;

	// --- FUNCTIONS ---
};
