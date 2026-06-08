// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HowToPlayWidget.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FHowToPlayDelegate);

/**
 * 
 */
UCLASS()
class SODNSTEEL_API UHowToPlayWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	FHowToPlayDelegate OnCloseClicked;

protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButtonWithText* CloseButton;

	void NativeConstruct() override;

private:
	UFUNCTION()
	void CloseButtonClicked();
};
