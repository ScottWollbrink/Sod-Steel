// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Sound/SoundBase.h" 
#include "Components/AudioComponent.h"
#include "SkillLawnMenu.generated.h"

class UButtonWithText;
/**
 * 
 */
UCLASS()
class SODNSTEEL_API USkillLawnMenu : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION()
	void SetCurrency(int NewValue);
protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UButtonWithText* StartGameButton;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UTextBlock* CurrencyText;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* BackgroundMusic;

	UPROPERTY()
	UAudioComponent* MusicComponent;

	virtual void NativeConstruct() override;
private:
	UFUNCTION()
	void CloseSkillLawn();
};
