#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PaintingNPC.generated.h"

class UPaperSpriteComponent;
class USphereComponent;

USTRUCT(BlueprintType)
struct FNPCContextLines {
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FName Context = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue", meta = (MultiLine = "true"))
	TArray<FText> Lines;
};

UCLASS()
class APaintingNPC : public AActor {
	GENERATED_BODY()

public:
	// --- VARIABLES ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FText SpeakerName = FText::FromString(TEXT("Stranger"));

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue", meta = (MultiLine = "true"))
	TArray<FText> DefaultLines;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	TArray<FNPCContextLines> ContextLines;

	UPROPERTY(EditAnywhere, Category = "Dialogue")
	bool bShowOnScreenText = true;

	// --- FUNCTIONS ---
	APaintingNPC();

	bool StartDialogue(AActor* Talker);

	bool Advance();

	UFUNCTION(BlueprintImplementableEvent, Category = "Dialogue")
	void OnDialogueLine(const FText& Speaker, const FText& Line, int32 Index, int32 Total);

	UFUNCTION(BlueprintImplementableEvent, Category = "Dialogue")
	void OnDialogueEnded();

protected:
	// --- VARIABLES ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UPaperSpriteComponent* Sprite;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* TalkSphere;

	// --- FUNCTIONS ---

private:
	// --- VARIABLES ---
	TArray<FText> CurrentLines;
	int32 LineIndex = 0;

	TWeakObjectPtr<AActor> CurrentTalker;

	// --- FUNCTIONS ---
	void ShowLine();
};
