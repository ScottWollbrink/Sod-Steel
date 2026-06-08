// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PauseMenu.generated.h"

/**
 * 
 */
UCLASS()
class SODNSTEEL_API UPauseMenu : public UUserWidget
{
	GENERATED_BODY()
public:

protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButtonWithText* ResumeButton;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UButtonWithText* OptionsButton;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UButtonWithText* MainMenuButton;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UOptionsMenu* OptionsMenu;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UVerticalBox* ButtonBox;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UScaleBox* PausedBox;

	void NativeConstruct() override;

private:
	UFUNCTION()
	void ShowOptionsMenu();
	UFUNCTION()
	void HideOptionsMenu();
	UFUNCTION()
	void RemovePauseMenu();
};
