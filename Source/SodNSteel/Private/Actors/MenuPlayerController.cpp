// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/MenuPlayerController.h"
#include "Widgets/MainMenu.h"
#include "Utility/SNSCheatManager.h"

AMenuPlayerController::AMenuPlayerController()
{
	PrimaryActorTick.bStartWithTickEnabled = false;
	bShowMouseCursor = true;
}

void AMenuPlayerController::BeginPlay()
{
	MainMenu = CreateWidget<UMainMenu>(this, MenuClass, "MainMenu");
	MainMenu->AddToViewport();


	FInputModeUIOnly InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways);
	InputMode.SetWidgetToFocus(MainMenu->TakeWidget());
	SetInputMode(InputMode);
}
