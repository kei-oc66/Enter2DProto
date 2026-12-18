#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PaintingRules.generated.h"

class UMaterialInterface;

UCLASS(BlueprintType)
class UPaintingRules : public UDataAsset {
	GENERATED_BODY()

public:
	// --- VARIABLES ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement", meta = (ClampMin = "0"))
	float GravityScale = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement", meta = (ClampMin = "0"))
	float JumpZVelocity = 500.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement", meta = (ClampMin = "0"))
	float MaxWalkSpeed = 500.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement", meta = (ClampMin = "0", ClampMax = "1"))
	float AirControl = 0.35f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera", meta = (ClampMin = "0"))
	float CameraDistance = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Style")
	UMaterialInterface* PostProcessMaterial = nullptr;

	// --- FUNCTIONS ---
};
