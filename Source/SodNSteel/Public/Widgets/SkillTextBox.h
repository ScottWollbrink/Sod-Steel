// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SkillTextBox.generated.h"

/**
 * 
 */
UCLASS()
class SODNSTEEL_API USkillTextBox : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetSkillName(FText Name);
	void SetSkillPrice(int Price);
	void SetSkillInfo(FText Info);

protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UTextBlock* SkillName;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UTextBlock* SkillPrice;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UTextBlock* SkillInfo;
};
