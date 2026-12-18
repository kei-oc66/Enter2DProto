#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaintingLock.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class APaintingPickup;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLockUnlocked);

UCLASS()
class APaintingLock : public AActor {
	GENERATED_BODY()

public:
	// --- VARIABLES ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lock")
	FName RequiredItemId = NAME_None;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Lock")
	TArray<AActor*> ActorsToOpen;

	UPROPERTY(BlueprintAssignable, Category = "Lock")
	FOnLockUnlocked OnUnlocked;

	UPROPERTY(BlueprintReadOnly, Category = "Lock")
	bool bUnlocked = false;

	// --- FUNCTIONS ---
	APaintingLock();

	UFUNCTION(BlueprintCallable, Category = "Lock")
	bool TryUseItem(APaintingPickup* Item);

protected:
	// --- VARIABLES ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* Trigger;

	// --- FUNCTIONS ---
};
