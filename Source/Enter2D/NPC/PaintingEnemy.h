#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaintingEnemy.generated.h"

class UBoxComponent;
class UPaperSpriteComponent;

/**
 * A walker that patrols left and right. Touching its sides kills the player;
 * landing on top of it defeats it and bounces the player.
 * It does not fall or follow slopes, so place it on flat ground on the player's plane.
 */
UCLASS()
class APaintingEnemy : public AActor {
	GENERATED_BODY()

public:
	APaintingEnemy();

	virtual void Tick(float DeltaSeconds) override;

	/** How far it walks from where it was placed, in each direction */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float PatrolDistance = 300.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float Speed = 120.f;

	/** How high the player bounces after stomping it */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float StompBounce = 700.f;

	/** How far below the enemy's top the player's feet can be and still count as a stomp */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float StompTolerance = 40.f;

	/** Tick if the enemy looks the wrong way when walking */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	bool bInvertFacing = false;

	/** Hook for particles, a squish sound... */
	UFUNCTION(BlueprintImplementableEvent, Category = "Enemy")
	void OnDefeated();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* Body;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UPaperSpriteComponent* Sprite;

	virtual void BeginPlay() override;

	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:
	float StartX = 0.f;
	float Direction = 1.f; // +1 toward world +X, -1 toward -X
	bool bDefeated = false;

	void UpdateFacing();
};
