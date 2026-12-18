#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enter2DCharacter.h"
#include "PaintingPickup.generated.h"

class UStaticMeshComponent;
class UPaperSpriteComponent;
class USphereComponent;

UCLASS()
class APaintingPickup : public AActor {
	GENERATED_BODY()

public:
	// --- VARIABLES ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	FName ItemId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	bool bStartsIn2D = false;

	// --- FUNCTIONS ---
	APaintingPickup();

	UFUNCTION(BlueprintCallable, Category = "Pickup")
	void SetDimension(EDimensionMode Mode);

	void OnPickedUp();
	void OnDropped();

	bool IsHeld() const {
		return bHeld;
	}

protected:
	// --- VARIABLES ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* Mesh3D;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UPaperSpriteComponent* Sprite2D;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* PickupSphere;

	// --- FUNCTIONS ---
	virtual void BeginPlay() override;

private:
	// --- VARIABLES ---
	bool bHeld = false;

	// --- FUNCTIONS ---
};
