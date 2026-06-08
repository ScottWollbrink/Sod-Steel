// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/ButtonWithText.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"

void UButtonWithText::NativePreConstruct()
{
	ButtonText->SetText(Text);
}

void UButtonWithText::NativeConstruct()
{
	Button->OnClicked.AddDynamic(this, &UButtonWithText::HandleClickButton);
}

void UButtonWithText::HandleClickButton()
{
	//UE_LOG(LogTemp, Warning, TEXT("Button clicked!"));
	OnClickedEvent.Broadcast();
}
