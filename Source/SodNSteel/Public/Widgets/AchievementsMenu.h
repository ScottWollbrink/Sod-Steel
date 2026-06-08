// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AchievementsMenu.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FAchievementsMenuDelegate);

/**
 * 
 */
UCLASS()
class SODNSTEEL_API UAchievementsMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	FAchievementsMenuDelegate OnAchievementsCloseClicked;

protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UScrollBox* AchievementScrollBox;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* CloseButton;

	void NativeConstruct() override;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UUserWidget> AchievementBoxClass;
private:
	UFUNCTION()
	void CloseButtonClicked();

};
