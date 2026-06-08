// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OptionsMenu.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOptionsDelegate);

/**
 * 
 */
UCLASS()
class SODNSTEEL_API UOptionsMenu : public UUserWidget
{
	GENERATED_BODY()
public:
	FOptionsDelegate OnApplyClicked;

protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButtonWithText* ApplyButton;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UComboBoxString* ResolutionComboBox;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UCheckBox* WindowedCheckBox;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UCheckBox* VSyncCheckBox;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class USlider* MasterVolumeSlider;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	USlider* SFXVolumeSlider;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	USlider* MusicVolumeSlider;

	//Spitballing here
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	class USoundMix* SoundMix;
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	class USoundClass* MasterVolumeClass;
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	USoundClass* SFXVolumeClass;
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	USoundClass* MusicVolumeClass;

	void NativeConstruct() override;

private:

	UFUNCTION()
	void ApplyButtonClicked();
	UFUNCTION()
	void LoadSettings(ESlateVisibility Visible);
	UFUNCTION()
	void ApplySettings();

	//This stuff probably needs slight refactoring but it's crunch time, so i don't have time to make it look nice.
	UFUNCTION()
	void ApplyMasterVolume(float Volume);
	UFUNCTION()
	void ApplySFXVolume(float Volume);
	UFUNCTION()
	void ApplyMusicVolume(float Volume);
};
