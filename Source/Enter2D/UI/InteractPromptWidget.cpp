#include "InteractPromptWidget.h"

#include "Components/TextBlock.h"
#include "Enter2DCharacter.h"

void UInteractPromptWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime) {
	Super::NativeTick(MyGeometry, InDeltaTime);

	TimeSinceRefresh += InDeltaTime;
	if (TimeSinceRefresh < RefreshInterval) {
		return;
	}
	TimeSinceRefresh = 0.f;

	if (PromptText == nullptr) {
		return;
	}

	const AEnter2DCharacter* Player = Cast<AEnter2DCharacter>(GetOwningPlayerPawn());
	const FText Prompt = (Player != nullptr) ? Player->GetInteractPrompt() : FText::GetEmpty();

	PromptText->SetText(Prompt);
	PromptText->SetVisibility(Prompt.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
}
