// Fill out your copyright notice in the Description page of Project Settings.


#include "Utility/SNSGameUserSettings.h"

USNSGameUserSettings::USNSGameUserSettings(const FObjectInitializer& ObjectInitializer) :
Super(ObjectInitializer),
MasterVolume(1),
SFXVolume(1),
MusicVolume(1)
{
}

USNSGameUserSettings* USNSGameUserSettings::GetSNSGameUserSettings()
{
	return Cast<USNSGameUserSettings>(UGameUserSettings::GetGameUserSettings());
}

void USNSGameUserSettings::SetMasterVolume(float Volume)
{
	MasterVolume = FMath::Clamp(Volume, 0, 1);
}

float USNSGameUserSettings::GetMasterVolume() const
{
	return MasterVolume;
}

void USNSGameUserSettings::SetSFXVolume(float Volume)
{
	SFXVolume = FMath::Clamp(Volume, 0, 1);
}

float USNSGameUserSettings::GetSFXVolume() const
{
	return SFXVolume;
}

void USNSGameUserSettings::SetMusicVolume(float Volume)
{
	MusicVolume = FMath::Clamp(Volume, 0, 1);
}

float USNSGameUserSettings::GetMusicVolume() const
{
	return MusicVolume;
}
