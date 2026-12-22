#include "PauseMenuWidget.h"
#include "Enter2DPlayerController.h"
#include "Components/Button.h"
#include "Kismet/KismetSystemLibrary.h"

void UPauseMenuWidget::NativeOnInitialized() {
	Super::NativeOnInitialized();

	ResumeButton->OnClicked.AddDynamic(this, &UPauseMenuWidget::OnResume);
	QuitButton->OnClicked.AddDynamic(this, &UPauseMenuWidget::OnQuit);
}

void UPauseMenuWidget::OnResume() {
	if (AEnter2DPlayerController* PC = GetOwningPlayer<AEnter2DPlayerController>()) {
		PC->TogglePause();
	}
}

void UPauseMenuWidget::OnQuit() {
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}
