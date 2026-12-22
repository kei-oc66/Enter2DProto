// Copyright Epic Games, Inc. All Rights Reserved.

#include "Enter2DPlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "Enter2D.h"
#include "Widgets/Input/SVirtualJoystick.h"

void AEnter2DPlayerController::BeginPlay() {
	Super::BeginPlay();

	// only spawn touch controls on local player controllers
	if (IsLocalPlayerController() && ShouldUseTouchControls()) {
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget) {
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogEnter2D, Error, TEXT("Could not spawn mobile controls widget."));
		}
	}
}

void AEnter2DPlayerController::SetupInputComponent() {
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController()) {
		// Add Input Mapping Contexts
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer())) {
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts) {
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!ShouldUseTouchControls()) {
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts) {
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}

	// Pause menu
	UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(InputComponent);
	if (Input && PauseAction) {
		Input->BindAction(PauseAction, ETriggerEvent::Started, this, &AEnter2DPlayerController::TogglePause);
	}
}

bool AEnter2DPlayerController::ShouldUseTouchControls() const {
	// are we on a mobile platform? Should we force touch?
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}

void AEnter2DPlayerController::TogglePause() {
	// Already paused: close the menu and carry on
	if (IsPaused()) {
		if (PauseMenu) {
			PauseMenu->RemoveFromParent();
		}
		SetInputMode(FInputModeGameOnly());
		SetShowMouseCursor(false);
		SetPause(false);
		return;
	}

	// Create the menu the first time it is needed, then reuse it
	if (!PauseMenu && PauseMenuClass) {
		PauseMenu = CreateWidget<UUserWidget>(this, PauseMenuClass);
	}

	if (!PauseMenu) {
		UE_LOG(LogEnter2D, Error, TEXT("Pause menu not created. Is PauseMenuClass set?"));
		return;
	}

	PauseMenu->AddToViewport(100); // above dialogue and prompts
	SetInputMode(FInputModeGameAndUI());
	SetShowMouseCursor(true);
	SetPause(true);
}
