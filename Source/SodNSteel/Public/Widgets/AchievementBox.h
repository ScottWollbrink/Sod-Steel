// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AchievementBox.generated.h"

/**
 * 
 */
UCLASS()
class SODNSTEEL_API UAchievementBox : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetAchievementName(FText Name);
	void SetAchievementDescription(FText Description);
	void SetAchievementProgress(int Current, int Goal);
	void SetCompleted();
	//Only use if achievement doesn't have progress to keep track of. (max progress = 1)
	void HideAchievementProgress();

protected:

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UBorder* BoxBorder;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UTextBlock* AchievementName;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UTextBlock* AchievementDescription;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UTextBlock* ProgressText;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UProgressBar* AchievementProgressBar;

private:

	float CompletedAlphaValue = .5f;
};
