// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "SNSGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class SODNSTEEL_API USNSGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:

	bool IsGamePaused;

	USNSGameInstance();

	UFUNCTION()
	void LoadLevelByNameSafe(FName LevelName);
	UFUNCTION()
	void LoadCurrentLevel();
	UFUNCTION()
	void QuitTheGame();
	UFUNCTION()
	void LoadMainMenu();
	//Should be moved to GameManager once we have it!
	void PauseGame();
	//Should be moved to GameManager once we have it!
	UFUNCTION()
	void UnpauseGame();

protected:
	TArray<FName> GameLevels;

private:
	FName CurrentLevelName;
};
