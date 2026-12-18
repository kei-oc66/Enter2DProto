#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaintingPortal.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class USceneCaptureComponent2D;
class UTextureRenderTarget2D;
class UMaterialInterface;
class UMaterialInstanceDynamic;
class UPaintingRules;
class AEnter2DCharacter;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFramePaintingChanged, FName, PaintingId);

USTRUCT(BlueprintType)
struct FPaintingContent {
	GENERATED_BODY()

	// --- VARIABLES ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Painting")
	AActor* Target = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Painting")
	UPaintingRules* Rules = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Painting")
	FName PaintingId = NAME_None;
};

UCLASS()
class APaintingPortal : public AActor {
	GENERATED_BODY()

public:
	// --- VARIABLES ---
	UPROPERTY(BlueprintAssignable, Category = "Portal")
	FOnFramePaintingChanged OnPaintingChanged;

	// --- FUNCTIONS ---
	APaintingPortal();

	bool TakePainting(FPaintingContent& Out);

	bool HangPainting(const FPaintingContent& In);

	void GetHallLanding(FVector& OutLocation, FRotator& OutRotation) const;

	bool IsEnterPortal() const {
		return bEntersPainting;
	}

	bool HasPainting() const {
		return TargetPoint != nullptr;
	}

	// getters
	FName GetPaintingId() const {
		return PaintingId;
	}

	FName GetRoomContext() const {
		return RoomContext;
	}

protected:
	// --- VARIABLES ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* FrameMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* CanvasMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* Trigger;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneCaptureComponent2D* Capture;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Portal")
	AActor* TargetPoint = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Portal")
	UPaintingRules* Rules = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Portal")
	bool bEntersPainting = true;

	UPROPERTY(EditAnywhere, Category = "Portal")
	float FadeTime = 0.35f;

	UPROPERTY(EditAnywhere, Category = "Portal")
	float ExitDistance = 250.f;

	UPROPERTY(EditAnywhere, Category = "Preview")
	UMaterialInterface* CanvasMaterial = nullptr;

	UPROPERTY(EditAnywhere, Category = "Preview")
	int32 PreviewWidth = 512;

	UPROPERTY(EditAnywhere, Category = "Preview")
	int32 PreviewHeight = 768;

	UPROPERTY(EditAnywhere, Category = "Preview")
	float PreviewDistance = 900.f;

	UPROPERTY(EditAnywhere, Category = "Preview")
	float ActivationDistance = 1500.f;

	UPROPERTY(EditAnywhere, Category = "Preview")
	FVector PreviewOffset = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Portal")
	FName PaintingId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Portal")
	FName RoomContext = FName("Normal");

	// --- FUNCTIONS ---
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION()
	void OnTriggerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
						  int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void DoTeleport();
	void FinishTransition();

	void SetupPreview();
	void ClearPreview();

private:
	// --- VARIABLES ---
	bool bBusy = false;

	TWeakObjectPtr<AEnter2DCharacter> PendingPlayer;

	FTimerHandle FadeTimer;

	UPROPERTY(Transient)
	UTextureRenderTarget2D* RenderTarget = nullptr;

	UPROPERTY(Transient)
	UMaterialInstanceDynamic* CanvasMID = nullptr;

	// --- FUNCTIONS ---
	void ApplyContextToVariants(FName InPaintingId, FName Context);
};
