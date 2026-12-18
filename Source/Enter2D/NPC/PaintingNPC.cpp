#include "PaintingNPC.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "PaperSpriteComponent.h"
#include "Enter2DCharacter.h"
#include "Portal/PaintingPortal.h"

// Same key every time so a new line replaces the previous one on screen
static constexpr int32 DialogueMessageKey = 7731;

APaintingNPC::APaintingNPC() {
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Sprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("Sprite"));
	Sprite->SetupAttachment(Root);
	Sprite->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Sprite);

	TalkSphere = CreateDefaultSubobject<USphereComponent>(TEXT("TalkSphere"));
	TalkSphere->SetupAttachment(Root);
	TalkSphere->InitSphereRadius(150.f);
	TalkSphere->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
}

bool APaintingNPC::StartDialogue(AActor* Talker) {
	// Pick lines for the room this painting is hanging in
	const TArray<FText>* Chosen = &DefaultLines;

	if (const AEnter2DCharacter* Player = Cast<AEnter2DCharacter>(Talker)) {
		if (const APaintingPortal* Frame = Player->ReturnPortal.Get()) {
			const FName Room = Frame->GetRoomContext();
			for (const FNPCContextLines& Entry : ContextLines) {
				if (Entry.Context == Room && Entry.Lines.Num() > 0) {
					Chosen = &Entry.Lines;
					break;
				}
			}
		}
	}

	if (Chosen->Num() == 0) {
		return false;
	}

	CurrentLines = *Chosen;
	LineIndex = 0;
	CurrentTalker = Talker;
	ShowLine();
	return true;
}

bool APaintingNPC::Advance() {
	LineIndex++;

	if (LineIndex >= CurrentLines.Num()) {
		CurrentLines.Reset();
		LineIndex = 0;

		if (bShowOnScreenText && GEngine != nullptr) {
			GEngine->AddOnScreenDebugMessage(DialogueMessageKey, 0.01f, FColor::White, TEXT(""));
		}

		if (AEnter2DCharacter* Player = Cast<AEnter2DCharacter>(CurrentTalker.Get())) {
			Player->HideDialogue();
		}
		CurrentTalker.Reset();

		OnDialogueEnded();
		return true;
	}

	ShowLine();
	return false;
}

void APaintingNPC::ShowLine() {
	const FText& Line = CurrentLines[LineIndex];

	if (bShowOnScreenText && GEngine != nullptr) {
		const bool bLast = (LineIndex == CurrentLines.Num() - 1);
		GEngine->AddOnScreenDebugMessage(DialogueMessageKey, 120.f, FColor::Yellow,
										 FString::Printf(TEXT("%s: %s   [%s]"), *SpeakerName.ToString(), *Line.ToString(),
														 bLast ? TEXT("F to close") : TEXT("F to continue")),
										 true, FVector2D(1.6f, 1.6f));
	}

	if (AEnter2DCharacter* Player = Cast<AEnter2DCharacter>(CurrentTalker.Get())) {
		Player->ShowDialogueLine(SpeakerName, Line, LineIndex == CurrentLines.Num() - 1);
	}

	OnDialogueLine(SpeakerName, Line, LineIndex, CurrentLines.Num());
}
