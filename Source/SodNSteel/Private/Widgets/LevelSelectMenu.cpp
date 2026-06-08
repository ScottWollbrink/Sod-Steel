// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/LevelSelectMenu.h"
#include "Components/Button.h"

void ULevelSelectMenu::NativeConstruct()
{
	CloseButton->OnClicked.AddDynamic(this, &ULevelSelectMenu::CloseButtonClicked);
}

void ULevelSelectMenu::CloseButtonClicked()
{
	OnLevelSelectCloseClicked.Broadcast();
}
