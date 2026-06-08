// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "SNSGameUserSettings.generated.h"

/**
 * 
 */
UCLASS()
class SODNSTEEL_API USNSGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()
public:

	static USNSGameUserSettings* GetSNSGameUserSettings();
	//Clamped between 0 and 1
	void SetMasterVolume(float Volume);
	float GetMasterVolume() const;
	//Clamped between 0 and 1
	void SetSFXVolume(float Volume);
	float GetSFXVolume() const;
	//Clamped between 0 and 1
	void SetMusicVolume(float Volume);
	float GetMusicVolume() const;

protected:
	UPROPERTY(Config)
	float MasterVolume;
	UPROPERTY(Config)
	float SFXVolume;
	UPROPERTY(Config)
	float MusicVolume;

	USNSGameUserSettings(const FObjectInitializer& ObjectInitializer);
private:

};
