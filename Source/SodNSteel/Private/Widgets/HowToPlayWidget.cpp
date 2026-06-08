// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/HowToPlayWidget.h"
#include "Widgets/ButtonWithText.h"
#include "Utility/SNSGameInstance.h"

void UHowToPlayWidget::NativeConstruct()
{
	CloseButton->OnClickedEvent.AddDynamic(this, &UHowToPlayWidget::CloseButtonClicked);
}

void UHowToPlayWidget::CloseButtonClicked()
{
	OnCloseClicked.Broadcast();
}
