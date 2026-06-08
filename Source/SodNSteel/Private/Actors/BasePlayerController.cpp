// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/BasePlayerController.h"
#include "Utility/SNSCheatManager.h"

void ABasePlayerController::BeginPlay()
{
	Super::BeginPlay();

	SNSCheats = NewObject<USNSCheatManager>(this, USNSCheatManager::StaticClass());
	CheatManager = SNSCheats;                 // overwrite the default
	CheatManager->InitCheatManager();

	FInputModeGameAndUI InputMode; //Has to be game and ui otherwise causes a bug where you have to click twice to attack??
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);
	bShowMouseCursor = true;
}
