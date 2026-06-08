// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/PauseMenu.h"
#include "Widgets/ButtonWithText.h"
#include "Utility/SNSGameInstance.h"
#include "Widgets/OptionsMenu.h"
#include "Components/VerticalBox.h"
#include "Components/ScaleBox.h"

void UPauseMenu::NativeConstruct()
{
	OptionsButton->OnClickedEvent.AddDynamic(this, &UPauseMenu::ShowOptionsMenu);
	OptionsMenu->OnApplyClicked.AddDynamic(this, &UPauseMenu::HideOptionsMenu);
	ResumeButton->OnClickedEvent.AddDynamic(this, &UPauseMenu::RemovePauseMenu);
	if (USNSGameInstance* GameInstance = Cast<USNSGameInstance>(GetGameInstance()))
	{
		ResumeButton->OnClickedEvent.AddDynamic(GameInstance, &USNSGameInstance::UnpauseGame);
		MainMenuButton->OnClickedEvent.AddDynamic(GameInstance, &USNSGameInstance::LoadMainMenu);
		MainMenuButton->OnClickedEvent.AddDynamic(GameInstance, &USNSGameInstance::UnpauseGame); //prevents crash
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Game Instance invalid!"));
	}
}

void UPauseMenu::ShowOptionsMenu()
{
	PausedBox->SetVisibility(ESlateVisibility::Hidden);
	ButtonBox->SetVisibility(ESlateVisibility::Hidden);

	//Load options for the menu?

	OptionsMenu->SetVisibility(ESlateVisibility::Visible);
}

void UPauseMenu::HideOptionsMenu()
{
	OptionsMenu->SetVisibility(ESlateVisibility::Hidden);

	//Save options for the menu?

	PausedBox->SetVisibility(ESlateVisibility::Visible);
	ButtonBox->SetVisibility(ESlateVisibility::Visible);
}

void UPauseMenu::RemovePauseMenu()
{
	this->RemoveFromViewport();
	this->RemoveFromParent();
}
