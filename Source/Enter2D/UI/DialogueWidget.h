#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DialogueWidget.generated.h"

class UTextBlock;

/**
 * The dialogue box. Make a Widget Blueprint with this as its parent and add text blocks named exactly:
 *   SpeakerText, LineText  (required)
 *   HintText               (optional, shows "[F] Continue" / "[F] Close")
 */
UCLASS(Abstract)
class UDialogueWidget : public UUserWidget {
	GENERATED_BODY()

public:
	void ShowLine(const FText& Speaker, const FText& Line, bool bLast);
	void HideDialogue();

	/** Hook for animations, sounds (a blip when a line appears, a fade in...). */
	UFUNCTION(BlueprintImplementableEvent, Category = "Dialogue")
	void OnLineShown();

protected:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* SpeakerText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* LineText;

	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* HintText;

	UPROPERTY(EditAnywhere, Category = "Dialogue")
	FText ContinueHint = FText::FromString(TEXT("[F] Continue"));

	UPROPERTY(EditAnywhere, Category = "Dialogue")
	FText CloseHint = FText::FromString(TEXT("[F] Close"));
};
