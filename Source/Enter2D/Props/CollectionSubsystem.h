#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "CollectionSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCollectionChanged, FName, CollectionId, int32, NewCount);

UCLASS()
class UCollectionSubsystem : public UGameInstanceSubsystem {
	GENERATED_BODY()

public:
	// --- VARIABLES ---
	UPROPERTY(BlueprintAssignable, Category = "Collection")
	FOnCollectionChanged OnCollectionChanged;

	// --- FUNCTIONS ---
	UFUNCTION(BlueprintCallable, Category = "Collection")
	int32 AddToCollection(FName CollectionId, int32 Amount = 1);

	UFUNCTION(BlueprintPure, Category = "Collection")
	int32 GetCount(FName CollectionId) const;

private:
	// --- VARIABLES ---
	UPROPERTY()
	TMap<FName, int32> Counts;

	// --- FUNCTIONS ---
};
