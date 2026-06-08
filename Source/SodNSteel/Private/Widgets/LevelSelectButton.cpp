// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/LevelSelectButton.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Utility/SNSGameInstance.h"
#include "Styling/SlateBrush.h"

void ULevelSelectButton::NativePreConstruct()
{
	LevelNameText->SetText(FText::FromName(LevelName));
	FButtonStyle Style = LevelButton->GetStyle();
	Style.Normal.SetResourceObject(ButtonImage);
	Style.Hovered.SetResourceObject(ButtonImage);
	Style.Pressed.SetResourceObject(ButtonImage);
	LevelButton->SetStyle(Style);
}

void ULevelSelectButton::NativeConstruct()
{
	LevelButton->OnClicked.AddDynamic(this, &ULevelSelectButton::HandleClickLevelButton);
}

void ULevelSelectButton::HandleClickLevelButton()
{
	USNSGameInstance* GameInstance = Cast<USNSGameInstance>(GetGameInstance());
	if (GameInstance)
	{
		GameInstance->LoadLevelByNameSafe(LevelNameInternal);
	}
}
