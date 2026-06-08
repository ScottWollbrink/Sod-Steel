// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h" 
#include "Animation/WidgetAnimation.h"
#include "AchivementWidget.generated.h"

/**
 * 
 */
UCLASS()
class SODNSTEEL_API UAchivementWidget : public UUserWidget
{
	GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, Category = "UI")
    void PlayShowAnimation();

    UFUNCTION(BlueprintCallable, Category = "UI")
    void SetAchievementText(const FString& AchivementText);

    UPROPERTY(meta = (BindWidget))
    UTextBlock* AchievementMSG;

    UPROPERTY(meta = (BindWidgetAnim), Transient)
    UWidgetAnimation* ShowAndHideAnimation;
};
