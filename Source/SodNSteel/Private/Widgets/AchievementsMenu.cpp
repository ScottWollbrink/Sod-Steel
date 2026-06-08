// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/AchievementsMenu.h"
#include "Components/ScrollBox.h"
#include "Utility/SNSGameInstance.h"
#include "Actors/AchievementSubsystem.h"
#include "Widgets/AchievementBox.h"
#include "Components/Button.h"

void UAchievementsMenu::NativeConstruct()
{
	CloseButton->OnClicked.AddDynamic(this, &UAchievementsMenu::CloseButtonClicked);

	if (USNSGameInstance* GI = Cast<USNSGameInstance>(GetGameInstance()))
	{
		if (UAchievementSubsystem* AchievementSystem = GI->GetSubsystem<UAchievementSubsystem>())
		{
			for (FAchievementData Achievement : AchievementSystem->GetAllAchievements())
			{
				UAchievementBox* AchBox = CreateWidget<UAchievementBox>(this, AchievementBoxClass);
				if (Achievement.bHidden && !Achievement.bUnlocked)
				{
					AchBox->SetAchievementName(FText::FromString("???"));
					AchBox->SetAchievementDescription(FText::FromString("???"));
				}
				else
				{
					AchBox->SetAchievementName(FText::FromString(Achievement.Title));
					AchBox->SetAchievementDescription(FText::FromString(Achievement.Description));
				}

				if (Achievement.ProgressRequired > 1)
				{
					AchBox->SetAchievementProgress(Achievement.Progress, Achievement.ProgressRequired);
				}
				else
				{
					AchBox->HideAchievementProgress();
				}

				if (Achievement.bUnlocked)
				{
					AchBox->SetCompleted();
				}

				AchievementScrollBox->AddChild(AchBox);
			}
		}
	}
}

void UAchievementsMenu::CloseButtonClicked()
{
	OnAchievementsCloseClicked.Broadcast();
}
