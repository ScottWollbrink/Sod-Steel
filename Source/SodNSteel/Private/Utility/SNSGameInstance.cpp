// Fill out your copyright notice in the Description page of Project Settings.


#include "Utility/SNSGameInstance.h"
#include "Widgets/OptionsMenu.h"
#include "Actors/AchievementSubsystem.h"

USNSGameInstance::USNSGameInstance() :
	GameLevels({ "MainMenu", "NewWorld" }), //Add to this when more levels are made
	CurrentLevelName(GameLevels[0]),
	IsGamePaused(false)
{
}

void USNSGameInstance::QuitTheGame()
{
	//UE_LOG(LogTemp, Warning, TEXT("Quitting the game!"));
	GetWorld()->GetGameInstance()->GetLocalPlayers()[0]->PlayerController->ConsoleCommand("quit");
}

void USNSGameInstance::LoadMainMenu()
{
	//UE_LOG(LogTemp, Warning, TEXT("Loading menu!"));
	LoadLevelByNameSafe("MainMenu");
}

void USNSGameInstance::PauseGame()
{
	IsGamePaused = true;
	GetFirstLocalPlayerController()->SetPause(true);
}

void USNSGameInstance::UnpauseGame()
{
	IsGamePaused = false;
	GetFirstLocalPlayerController()->SetPause(false);
}

void USNSGameInstance::LoadLevelByNameSafe(FName LevelName)
{
	if (GameLevels.Find(LevelName) != -1) //-1 returns from Find() if item is not found.
	{
		CurrentLevelName = LevelName;
		GEngine->SetClientTravel(GetWorld(), *LevelName.ToString(), TRAVEL_Absolute);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Level is not valid in SNSGameInstance!"));
	}
}

void USNSGameInstance::LoadCurrentLevel()
{
	LoadLevelByNameSafe(CurrentLevelName);
}
