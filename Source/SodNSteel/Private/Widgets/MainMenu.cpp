// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/MainMenu.h"
#include "Utility/SNSGameInstance.h"
#include "Widgets/ButtonWithText.h"
#include "Widgets/LevelSelectMenu.h"
#include "Widgets/OptionsMenu.h"
#include "Widgets/HowToPlayWidget.h"
#include "Components/VerticalBox.h"
#include "Components/ScaleBox.h"
#include "Widgets/AchievementsMenu.h"
#include "Widgets/SkillLawnMenu.h"
#include "Components/Button.h"

void UMainMenu::NativeConstruct()
{
	OptionsButton->OnClickedEvent.AddDynamic(this, &UMainMenu::ShowOptionsMenu);
	OptionsMenu->OnApplyClicked.AddDynamic(this, &UMainMenu::HideOptionsMenu);
	HowToPlayButton->OnClickedEvent.AddDynamic(this, &UMainMenu::ShowHowToPlay);
	HowToPlayWidget->OnCloseClicked.AddDynamic(this, &UMainMenu::HideHowToPlay);
	LevelSelectMenu->OnLevelSelectCloseClicked.AddDynamic(this, &UMainMenu::HideLevelSelect);
	AchievementsMenu->OnAchievementsCloseClicked.AddDynamic(this, &UMainMenu::HideAchievementsMenu);
	if (BackgroundMusic && GetWorld())
	{
		MusicComponent = NewObject<UAudioComponent>(this);
		MusicComponent->bAutoActivate = false;  
		MusicComponent->bIsUISound = true;  
		MusicComponent->SetSound(BackgroundMusic);
		MusicComponent->RegisterComponentWithWorld(GetWorld());
		MusicComponent->Play(); 
	}
	if (USNSGameInstance* GameInstance = Cast<USNSGameInstance>(GetGameInstance()))
	{
		StartButton->OnClickedEvent.AddDynamic(this, &UMainMenu::ShowLevelSelect);
		QuitGameButton->OnClickedEvent.AddDynamic(GameInstance, &USNSGameInstance::QuitTheGame);
		AchievementsButton->OnClickedEvent.AddDynamic(this, &UMainMenu::ShowAchievementsMenu);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Game Instance invalid!"));
	}
}

void UMainMenu::HideMainMenu()
{
	TitleBox->SetVisibility(ESlateVisibility::Hidden);
	ButtonBox->SetVisibility(ESlateVisibility::Hidden);
}

void UMainMenu::ShowMainMenu()
{
	TitleBox->SetVisibility(ESlateVisibility::Visible);
	ButtonBox->SetVisibility(ESlateVisibility::Visible);
}

void UMainMenu::ShowOptionsMenu()
{
	HideMainMenu();

	OptionsMenu->SetVisibility(ESlateVisibility::Visible);
}

void UMainMenu::HideOptionsMenu()
{
	OptionsMenu->SetVisibility(ESlateVisibility::Hidden);

	ShowMainMenu();
}

void UMainMenu::ShowHowToPlay()
{
	HideMainMenu();

	HowToPlayWidget->SetVisibility(ESlateVisibility::Visible);
}

void UMainMenu::HideHowToPlay()
{
	HowToPlayWidget->SetVisibility(ESlateVisibility::Hidden);

	ShowMainMenu();
}

void UMainMenu::ShowLevelSelect()
{
	HideMainMenu();

	LevelSelectMenu->SetVisibility(ESlateVisibility::Visible);
}

void UMainMenu::HideLevelSelect()
{
	LevelSelectMenu->SetVisibility(ESlateVisibility::Hidden);

	ShowMainMenu();
}

void UMainMenu::ShowAchievementsMenu()
{
	HideMainMenu();

	AchievementsMenu->SetVisibility(ESlateVisibility::Visible);
}

void UMainMenu::HideAchievementsMenu()
{
	AchievementsMenu->SetVisibility(ESlateVisibility::Hidden);

	ShowMainMenu();
}
