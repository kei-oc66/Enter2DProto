#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InteractPromptWidget.generated.h"

class UTextBlock;

UCLASS(Abstract)
class UInteractPromptWidget : public UUserWidget {
	GENERATED_BODY()

protected:
	// --- VARIABLES ---
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* PromptText;

	UPROPERTY(EditAnywhere, Category = "Prompt")
	float RefreshInterval = 0.1f;

private:
	// --- VARIABLES ---
	float TimeSinceRefresh = 0.f;
};
