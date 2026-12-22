// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Enter2DPlayerController.generated.h"

class UInputAction;
class UInputMappingContext;
class UUserWidget;

/**
 *  Player controller: input mappings, touch controls and the pause menu
 */
UCLASS(abstract, config = "Game")
class AEnter2DPlayerController : public APlayerController {
	GENERATED_BODY()

public:
	/** Opens the pause menu, or closes it if the game is already paused */
	UFUNCTION(BlueprintCallable, Category = "Pause")
	void TogglePause();

protected:
	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category = "Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;

	/** Input Mapping Contexts that are not used with touch controls */
	UPROPERTY(EditAnywhere, Category = "Input|Input Mappings")
	TArray<UInputMappingContext*> MobileExcludedMappingContexts;

	/** Mobile controls widget to spawn */
	UPROPERTY(EditAnywhere, Category = "Input|Touch Controls")
	TSubclassOf<UUserWidget> MobileControlsWidgetClass;

	/** Pointer to the mobile controls widget */
	UPROPERTY()
	TObjectPtr<UUserWidget> MobileControlsWidget;

	/** If true, the player will use touch controls even if not playing on a mobile platform */
	UPROPERTY(EditAnywhere, Config, Category = "Input|Touch Controls")
	bool bForceTouchControls = false;

	/** Input Action that opens and closes the pause menu (needs Trigger When Paused) */
	UPROPERTY(EditAnywhere, Category = "Pause")
	TObjectPtr<UInputAction> PauseAction;

	/** Widget Blueprint (parent: PauseMenuWidget) shown while paused */
	UPROPERTY(EditAnywhere, Category = "Pause")
	TSubclassOf<UUserWidget> PauseMenuClass;

	/** Gameplay initialization */
	virtual void BeginPlay() override;

	/** Input mapping context setup and pause binding */
	virtual void SetupInputComponent() override;

	/** Returns true if the player should use touch controls */
	bool ShouldUseTouchControls() const;

private:
	UPROPERTY()
	TObjectPtr<UUserWidget> PauseMenu;
};
