// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/OptionsMenu.h"
#include "Widgets/ButtonWithText.h"
#include "Components/ComboBoxString.h"
#include "Components/CheckBox.h"
#include "Components/Slider.h"
#include "Utility/SNSGameUserSettings.h"
#include "AudioDevice.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundMix.h"

void UOptionsMenu::NativeConstruct()
{
	Super::NativeConstruct();
	ApplyButton->OnClickedEvent.AddDynamic(this, &UOptionsMenu::ApplyButtonClicked);
	ApplyButton->OnClickedEvent.AddDynamic(this, &UOptionsMenu::ApplySettings);
	OnVisibilityChanged.AddDynamic(this, &UOptionsMenu::LoadSettings);

	MasterVolumeSlider->OnValueChanged.AddDynamic(this, &UOptionsMenu::ApplyMasterVolume);
	SFXVolumeSlider->OnValueChanged.AddDynamic(this, &UOptionsMenu::ApplySFXVolume);
	MusicVolumeSlider->OnValueChanged.AddDynamic(this, &UOptionsMenu::ApplyMusicVolume);

	//Hate that I have to do this, but it fixes a minor bug. WORTH IT!!! There has to 100% be a better way to do this because i really don't know right now.
	LoadSettings(ESlateVisibility::Visible);
	MasterVolumeSlider->OnValueChanged.Broadcast(MasterVolumeSlider->GetValue());
	UE_LOG(LogTemp, Warning, TEXT("Master volume slider at %f"), MasterVolumeSlider->GetValue());
	SFXVolumeSlider->OnValueChanged.Broadcast(SFXVolumeSlider->GetValue());
	UE_LOG(LogTemp, Warning, TEXT("SFX volume slider at %f"), SFXVolumeSlider->GetValue());
	MusicVolumeSlider->OnValueChanged.Broadcast(MusicVolumeSlider->GetValue());
	UE_LOG(LogTemp, Warning, TEXT("Music volume slider at %f"), MusicVolumeSlider->GetValue());
}

void UOptionsMenu::ApplyButtonClicked()
{
	OnApplyClicked.Broadcast();
}

void UOptionsMenu::LoadSettings(ESlateVisibility Visible)
{
	if (Visible == ESlateVisibility::Visible)
	{
		UE_LOG(LogTemp, Warning, TEXT("Settings loaded"));
		USNSGameUserSettings* Settings = USNSGameUserSettings::GetSNSGameUserSettings();

		//Resolution
		FIntPoint Res = Settings->GetScreenResolution();
		if (Res.Y == 720)
		{
			ResolutionComboBox->SetSelectedIndex(0);
		}
		else if (Res.Y == 1080)
		{
			ResolutionComboBox->SetSelectedIndex(1);
		}
		else
		{
			ResolutionComboBox->SetSelectedIndex(2);
		}
		
		//Windowed?
		if (Settings->GetFullscreenMode() == EWindowMode::Windowed)
		{
			WindowedCheckBox->SetIsChecked(true);
		}
		else
		{
			WindowedCheckBox->SetIsChecked(false);
		}

		//VSync?
		if (Settings->IsVSyncEnabled())
		{
			VSyncCheckBox->SetIsChecked(true);
		}
		else
		{
			VSyncCheckBox->SetIsChecked(false);
		}

		//Master Volume
		MasterVolumeSlider->SetValue(Settings->GetMasterVolume());

		//SFX Volume
		SFXVolumeSlider->SetValue(Settings->GetSFXVolume());

		//Music Volume
		MusicVolumeSlider->SetValue(Settings->GetMusicVolume());
	}
}

void UOptionsMenu::ApplySettings()
{
	USNSGameUserSettings* Settings = USNSGameUserSettings::GetSNSGameUserSettings();

	//Resolution
	int Index = ResolutionComboBox->GetSelectedIndex();
	if (Index == 0)
	{
		Settings->SetScreenResolution(FIntPoint(1280, 720));
	}
	else if (Index == 1)
	{
		Settings->SetScreenResolution(FIntPoint(1920, 1080));
	}
	else
	{
		Settings->SetScreenResolution(FIntPoint(2560, 1440));
	}

	//Windowed?
	if (WindowedCheckBox->IsChecked())
	{
		Settings->SetFullscreenMode(EWindowMode::Windowed);
	}
	else
	{
		Settings->SetFullscreenMode(EWindowMode::Fullscreen);
	}

	//VSync?
	Settings->SetVSyncEnabled(VSyncCheckBox->IsChecked());

	//Volume
	Settings->SetMasterVolume(MasterVolumeSlider->GetValue());
	Settings->SetSFXVolume(SFXVolumeSlider->GetValue());
	Settings->SetMusicVolume(MusicVolumeSlider->GetValue());

	Settings->ApplySettings(true);

	UE_LOG(LogTemp, Warning, TEXT("Settings Applied"));
}

void UOptionsMenu::ApplyMasterVolume(float Volume)
{
	UE_LOG(LogTemp, Warning, TEXT("Master volume slider at %f"), Volume);
	FAudioDeviceHandle AudioDevice = GetWorld()->GetAudioDevice();
	AudioDevice->SetSoundMixClassOverride(SoundMix, MasterVolumeClass, Volume, 1, 0, true);
	AudioDevice->PushSoundMixModifier(SoundMix);
}

void UOptionsMenu::ApplySFXVolume(float Volume)
{
	UE_LOG(LogTemp, Warning, TEXT("SFX volume slider at %f"), Volume);
	FAudioDeviceHandle AudioDevice = GetWorld()->GetAudioDevice();
	AudioDevice->SetSoundMixClassOverride(SoundMix, SFXVolumeClass, Volume, 1, 0, true);
	AudioDevice->PushSoundMixModifier(SoundMix);
}

void UOptionsMenu::ApplyMusicVolume(float Volume)
{
	UE_LOG(LogTemp, Warning, TEXT("Music volume slider at %f"), Volume);
	FAudioDeviceHandle AudioDevice = GetWorld()->GetAudioDevice();
	AudioDevice->SetSoundMixClassOverride(SoundMix, MusicVolumeClass, Volume, 1, 0, true);
	AudioDevice->PushSoundMixModifier(SoundMix);
}
