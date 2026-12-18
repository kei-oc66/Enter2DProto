#include "PaintingFinishZone.h"

#include "Components/BoxComponent.h"
#include "Engine/Engine.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

APaintingFinishZone::APaintingFinishZone() {
	PrimaryActorTick.bCanEverTick = false;

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	SetRootComponent(Trigger);
	Trigger->SetBoxExtent(FVector(150.f, 150.f, 150.f));
	Trigger->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &APaintingFinishZone::OnOverlap);
}

void APaintingFinishZone::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) {
	if (bFinished) {
		return;
	}

	ACharacter* Player = Cast<ACharacter>(OtherActor);
	if (Player == nullptr || !Player->IsPlayerControlled()) {
		return;
	}

	bFinished = true;

	if (GEngine != nullptr) {
		GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Green, FinishMessage.ToString(), true, FVector2D(2.f, 2.f));
	}

	OnGameFinished(Player);

	if (!LevelToOpen.IsNone()) {
		GetWorldTimerManager().SetTimer(LevelTimer, this, &APaintingFinishZone::OpenNextLevel, FMath::Max(OpenLevelDelay, 0.1f), false);
	}
}

void APaintingFinishZone::OpenNextLevel() {
	UGameplayStatics::OpenLevel(this, LevelToOpen);
}
