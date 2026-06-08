// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LevelSelectButton.generated.h"

//DECLARE_DYNAMIC_MULTICAST_DELEGATE(FLevelSelectButtonDelegate);

/**
 * 
 */
UCLASS()
class SODNSTEEL_API ULevelSelectButton : public UUserWidget
{
	GENERATED_BODY()

public:
	//FLevelSelectButtonDelegate OnLevelClickedEvent;
protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* LevelButton;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UTextBlock* LevelNameText;
	UPROPERTY(BlueprintReadOnly, EditInstanceOnly)
	UTexture2D* ButtonImage;
	UPROPERTY(BlueprintReadOnly, EditInstanceOnly)
	FName LevelName;
	UPROPERTY(BlueprintReadOnly, EditInstanceOnly)
	FName LevelNameInternal;

	void NativePreConstruct() override;
	void NativeConstruct() override;

private:
	UFUNCTION()
	void HandleClickLevelButton();
	
};
