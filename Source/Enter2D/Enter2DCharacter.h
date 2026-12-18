#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "Portal/PaintingPortal.h"
#include "Enter2DCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
class UPaperSpriteComponent;
class APaintingPickup;
class UPaintingRules;
class UMaterialInterface;
class APaintingNPC;
class UInteractPromptWidget;
class APaintingCameraBounds;
class UDialogueWidget;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UENUM(BlueprintType)
enum class EDimensionMode : uint8 {
	ThreeD,
	TwoD
};

UENUM(BlueprintType)
enum class EPotionEffect : uint8 {
	None,
	Speed,
	HighJump,
	Shield
};

UCLASS(abstract)
class AEnter2DCharacter : public ACharacter {
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	/** Sprite shown instead of the 3D mesh while inside a painting */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UPaperSpriteComponent* Sprite2D;

	UPROPERTY(Transient)
	UMaterialInterface* ActivePostProcess = nullptr;

protected:
	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MouseLookAction;

	/** Camera distance while inside a painting */
	UPROPERTY(EditAnywhere, Category = "2D")
	float PaintingArmLength = 900.f;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* RehangAction; // Digital

	/** How close you must be to a frame to take or hang a painting */
	UPROPERTY(EditAnywhere, Category = "Rehang")
	float RehangRange = 300.f;

	void Rehang(const FInputActionValue& Value);

	virtual void Tick(float DeltaSeconds) override;

public:
	/** Constructor */
	AEnter2DCharacter();

	UPROPERTY(BlueprintReadOnly, Category = "2D")
	EDimensionMode DimensionMode = EDimensionMode::ThreeD;

	UFUNCTION(BlueprintCallable, Category = "2D")
	void EnterPaintingMode(const FVector& PlaneOrigin, const FVector& PlaneNormal, const UPaintingRules* Rules = nullptr);

	UFUNCTION(BlueprintCallable, Category = "2D")
	void ExitPaintingMode();

	FText GetInteractPrompt() const;

	/** Console tests: press ~ and type Test2D / Test3D */
	UFUNCTION(Exec)
	void Test2D();

	UFUNCTION(Exec)
	void Test3D();

	void ShowDialogueLine(const FText& Speaker, const FText& Line, bool bLast);
	void HideDialogue();

	/** The frame we last entered a painting through, so exits return to it */
	TWeakObjectPtr<APaintingPortal> ReturnPortal;

	/** Kills the player. A shield absorbs the hit unless bBypassShield is set (falling out of the world, for example). */
	void Die(bool bBypassShield = false);

	void ApplyPotion(EPotionEffect Effect, float Duration, float Strength);
	void ClearPotionEffects();

	void SetCheckpoint(const FVector& Location) {
		CheckpointLocation = Location;
	}

private:
	// Saved 3D camera rotation
	FRotator OriginalControlRotation;

	// Saved movement rotation setting
	bool bOriginalOrientRotationToMovement = true;

	// Saved camera distance
	float OriginalCameraArmLength = 400.f;

	// Plane the player is locked to while in 2D
	FVector PaintingPlaneNormal = FVector(0.f, -1.f, 0.f);

	float OriginalGravityScale = 1.f;
	float OriginalJumpZVelocity = 500.f;
	float OriginalMaxWalkSpeed = 500.f;
	float OriginalAirControl = 0.35f;

	FPaintingContent HeldPainting;
	bool bHoldingPainting = false;

	FVector CheckpointLocation = FVector::ZeroVector;
	bool bDead = false;
	FTimerHandle RespawnTimer;
	void Respawn();

	float SpeedFactor = 1.f;
	float JumpFactor = 1.f;
	bool bHasShield = false;
	float InvulnerableUntil = 0.f;
	FTimerHandle SpeedTimer;
	FTimerHandle JumpTimer;
	FTimerHandle ShieldTimer;

	void EndSpeedBoost();
	void EndJumpBoost();
	void EndShield();

protected:
	virtual void BeginPlay() override;
	/** Initialize input action bindings */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** Called for movement input */
	void Move(const FInputActionValue& Value);
	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* InteractAction; // Digital

	/** Where a carried item is held (above the head) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* CarrySlot;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UInteractPromptWidget> PromptWidgetClass;

	/** Widget Blueprint (parent: DialogueWidget) used for conversations */
	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UDialogueWidget> DialogueWidgetClass;

	void Interact(const FInputActionValue& Value);

	/** Seconds for the fade out and back in when you die */
	UPROPERTY(EditAnywhere, Category = "2D|Respawn")
	float RespawnFadeTime = 0.15f;

public:
	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles look inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoLook(float Yaw, float Pitch);

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoJumpStart();

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoJumpEnd();

	UPROPERTY(BlueprintReadOnly, Category = "Carry")
	APaintingPickup* HeldItem = nullptr;

private:
	TWeakObjectPtr<APaintingNPC> ActiveNPC;

	TWeakObjectPtr<APaintingCameraBounds> CameraBounds;
	void UpdateClampedCamera();

	UPROPERTY()
	UDialogueWidget* DialogueWidget = nullptr;

public:
	// Getters
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const {
		return CameraBoom;
	}

	FORCEINLINE class UCameraComponent* GetFollowCamera() const {
		return FollowCamera;
	}

protected:
	/** How fast you fall while clinging to a wall */
	UPROPERTY(EditAnywhere, Category = "2D|Wall")
	float WallSlideSpeed = 120.f;

	UPROPERTY(EditAnywhere, Category = "2D|Wall")
	float WallJumpHorizontalSpeed = 800.f;

	UPROPERTY(EditAnywhere, Category = "2D|Wall")
	float WallJumpVerticalSpeed = 600.f;

	/** Upward kick as a multiple of the normal jump speed (1 = same as a normal jump) */
	UPROPERTY(EditAnywhere, Category = "2D|Wall")
	float WallJumpVerticalScale = 1.0f;

	/** Seconds after a wall jump during which steering is ignored and the kick is not slowed down */
	UPROPERTY(EditAnywhere, Category = "2D|Wall")
	float WallJumpLockTime = 0.2f;

	/** How far beyond the capsule to look for a wall */
	UPROPERTY(EditAnywhere, Category = "2D|Wall")
	float WallCheckDistance = 12.f;

	/** After a wall jump you can't grab a wall for this long, so you don't stick straight back on it */
	UPROPERTY(EditAnywhere, Category = "2D|Wall")
	float WallRegrabDelay = 0.2f;

private:
	bool bWallSliding = false;
	float WallSide = 0.f;
	float NoWallGrabUntil = 0.f;

	float WallJumpLockUntil = 0.f;
	bool bBrakingOverridden = false;
	float SavedBrakingFalling = 0.f;

	void UpdateWallSlide();
	void WallJump();
};
