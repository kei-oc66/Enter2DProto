#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaintingVariant.generated.h"

UCLASS()
class APaintingVariant : public AActor {
	GENERATED_BODY()

public:
	// --- VARIABLES ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Variant")
	FName PaintingId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Variant")
	TArray<FName> ActiveInContexts;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Variant")
	TArray<AActor*> Targets;

	// --- FUNCTIONS ---
	APaintingVariant();

	void ApplyContext(FName Context);

	UFUNCTION(BlueprintImplementableEvent, Category = "Variant")
	void OnContextApplied(FName Context, bool bActive);
};
