// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LevelSelectMenu.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FLevelSelectDelegate);

/**
 * 
 */
UCLASS()
class SODNSTEEL_API ULevelSelectMenu : public UUserWidget
{
	GENERATED_BODY()
public:
	FLevelSelectDelegate OnLevelSelectCloseClicked;

protected:
	UPROPERTY(meta = (BindWidget))
	class UButton* CloseButton;

	void NativeConstruct() override;

private:
	UFUNCTION()
	void CloseButtonClicked();
};
