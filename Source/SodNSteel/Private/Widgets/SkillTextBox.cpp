// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/SkillTextBox.h"
#include "Components/TextBlock.h"

void USkillTextBox::SetSkillName(FText Name)
{
	SkillName->SetText(Name);
}

void USkillTextBox::SetSkillPrice(int Price)
{
	if (Price < 0)
	{
		SkillPrice->SetVisibility(ESlateVisibility::Collapsed); //Hide if -1 is ever recieved, meaning skill is maxed.
	}
	else
	{
		SkillPrice->SetText(FText::FromString(" - " + FString::FromInt(Price))); //otherwise, set the price.
	}
}

void USkillTextBox::SetSkillInfo(FText Info)
{
	SkillInfo->SetText(Info);
}
