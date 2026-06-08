// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Sound/SoundBase.h" 
#include "Components/AudioComponent.h"
#include "MainMenu.generated.h"

/**
 * 
 */
UCLASS()
class SODNSTEEL_API UMainMenu : public UUserWidget
{
	GENERATED_BODY()
public:

protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButtonWithText* StartButton;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UButtonWithText* OptionsButton;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UButtonWithText* HowToPlayButton;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UButtonWithText* AchievementsButton;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UButtonWithText* QuitGameButton;
	//UPROPERTY(meta = (BindWidget))
	//UButtonWithText* SkillLawnButton;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UVerticalBox* ButtonBox;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UScaleBox* TitleBox;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class ULevelSelectMenu* LevelSelectMenu;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UOptionsMenu* OptionsMenu;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UHowToPlayWidget* HowToPlayWidget;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UAchievementsMenu* AchievementsMenu;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio") 
	USoundBase* BackgroundMusic; 

	UPROPERTY()
	UAudioComponent* MusicComponent; 

	void NativeConstruct() override;

private:
	void HideMainMenu();
	void ShowMainMenu();
	UFUNCTION()
	void ShowOptionsMenu();
	UFUNCTION()
	void HideOptionsMenu();
	UFUNCTION()
	void ShowHowToPlay();
	UFUNCTION()
	void HideHowToPlay();
	UFUNCTION()
	void ShowLevelSelect();
	UFUNCTION()
	void HideLevelSelect();
	UFUNCTION()
	void ShowAchievementsMenu();
	UFUNCTION()
	void HideAchievementsMenu();
};
