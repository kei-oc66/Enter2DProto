#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaintingReactor.generated.h"

class APaintingPortal;

UCLASS()
class APaintingReactor : public AActor {
	GENERATED_BODY()

public:
	// --- VARIABLES
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Reactor")
	APaintingPortal* WatchedFrame = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Reactor")
	FName RequiredPaintingId = NAME_None;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Reactor")
	TArray<AActor*> Targets;

	UPROPERTY(BlueprintReadOnly, Category = "Reactor")
	bool bActive = false;

	// --- FUNCTIONS ---
	APaintingReactor();

	UFUNCTION(BlueprintImplementableEvent, Category = "Reactor")
	void OnReactorChanged(bool bNowActive);

protected:
	// --- VARIABLES

	// --- FUNCTIONS ---
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnFrameChanged(FName NewPaintingId);

private:
	// --- VARIABLES

	// --- FUNCTIONS ---
	void Evaluate();
};
