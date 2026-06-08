// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/AchivementWidget.h"

void UAchivementWidget::PlayShowAnimation()
{
	if (ShowAndHideAnimation)
	{
		PlayAnimation(ShowAndHideAnimation);
	}
}

void UAchivementWidget::SetAchievementText(const FString& AchivementText)
{
	if (AchievementMSG) 
	{
		AchievementMSG->SetText(FText::FromString(AchivementText)); 
	}
}
