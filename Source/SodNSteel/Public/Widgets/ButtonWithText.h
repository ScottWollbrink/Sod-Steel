// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ButtonWithText.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FButtonDelegate);

/**
 * 
 */
UCLASS()
class SODNSTEEL_API UButtonWithText : public UUserWidget
{
	GENERATED_BODY()
public:
	FButtonDelegate OnClickedEvent;
protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* Button;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UTextBlock* ButtonText;
	UPROPERTY(BlueprintReadOnly, EditInstanceOnly)
	FText Text;

	void NativePreConstruct() override;
	void NativeConstruct() override;

private:
	UFUNCTION()
	void HandleClickButton();
};
