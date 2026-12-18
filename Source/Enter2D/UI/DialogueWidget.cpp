#include "DialogueWidget.h"

#include "Components/TextBlock.h"

void UDialogueWidget::ShowLine(const FText& Speaker, const FText& Line, bool bLast) {
	if (SpeakerText != nullptr) {
		SpeakerText->SetText(Speaker);
	}
	if (LineText != nullptr) {
		LineText->SetText(Line);
	}
	if (HintText != nullptr) {
		HintText->SetText(bLast ? CloseHint : ContinueHint);
	}

	SetVisibility(ESlateVisibility::HitTestInvisible);
	OnLineShown();
}

void UDialogueWidget::HideDialogue() {
	SetVisibility(ESlateVisibility::Collapsed);
}
