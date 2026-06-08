// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ResultsWidget.generated.h"

/**
 * 
 */
UCLASS()
class SODNSTEEL_API UResultsWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	void SetWin();

protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UWidgetSwitcher* ResultsSwitch;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButtonWithText* RestartButton;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UButtonWithText* MainMenuButton;

	void NativeConstruct() override;

private:
};
