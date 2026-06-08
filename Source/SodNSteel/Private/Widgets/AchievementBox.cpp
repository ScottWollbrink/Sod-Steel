// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/AchievementBox.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Components/Border.h"

void UAchievementBox::SetAchievementName(FText Name)
{
	AchievementName->SetText(Name);
}

void UAchievementBox::SetAchievementDescription(FText Description)
{
	AchievementDescription->SetText(Description);
}

void UAchievementBox::SetAchievementProgress(int Current, int Goal)
{
	FText Text = FText(FText::FromString(FString::FromInt(Current) + " / " + FString::FromInt(Goal)));
	ProgressText->SetText(Text);
	AchievementProgressBar->SetPercent((float)Current / (float)Goal);
}

void UAchievementBox::SetCompleted()
{
	FLinearColor BoxColor = BoxBorder->Background.TintColor.GetSpecifiedColor();
	BoxColor.A = CompletedAlphaValue;
	BoxBorder->Background.TintColor = FSlateColor(BoxColor);
}

void UAchievementBox::HideAchievementProgress()
{
	ProgressText->SetVisibility(ESlateVisibility::Collapsed);
	AchievementProgressBar->SetVisibility(ESlateVisibility::Collapsed);
}
