// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/ResultsWidget.h"
#include "Widgets/ButtonWithText.h"
#include "Components/WidgetSwitcher.h"
#include "Utility/SNSGameInstance.h"

void UResultsWidget::NativeConstruct()
{
	if (USNSGameInstance* GameInstance = Cast<USNSGameInstance>(GetGameInstance()))
	{
		RestartButton->OnClickedEvent.AddDynamic(GameInstance, &USNSGameInstance::LoadCurrentLevel);
		RestartButton->OnClickedEvent.AddDynamic(GameInstance, &USNSGameInstance::UnpauseGame);
		MainMenuButton->OnClickedEvent.AddDynamic(GameInstance, &USNSGameInstance::LoadMainMenu);
		MainMenuButton->OnClickedEvent.AddDynamic(GameInstance, &USNSGameInstance::UnpauseGame);
	}
}

void UResultsWidget::SetWin()
{
	ResultsSwitch->SetActiveWidgetIndex(1);
}