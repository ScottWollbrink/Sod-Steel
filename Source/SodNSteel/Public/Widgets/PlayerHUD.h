// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "PlayerHUD.generated.h"

//Create delegate for CountdownTimer for SetTime(float).
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCountdownDelegate, float, Time);

/**
 *
 */
UCLASS()
class SODNSTEEL_API UPlayerHUD : public UUserWidget
{
	GENERATED_BODY()
public:

	FCountdownDelegate CurrentTimeDel;
	//FCountdownDelegate StartTimeDel;

	UFUNCTION()
	void SetHealth(float NewValue, float MaxValue);
	UFUNCTION()
	void SetStamina(float NewValue, float MaxValue);
	UFUNCTION()
	void SetCurrency(int NewValue);

	void SetFPSTextVisibility(ESlateVisibility Vis);

	UPROPERTY(meta = (BindWidget))
	UTextBlock* PressG; 
	//void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UVerticalBox* BossSpawnElements;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UCountdownTimer* BossTimer;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UProgressBar* HealthBar;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UProgressBar* StaminaBar;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UTextBlock* CurrencyText;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UTextBlock* FPSText;


	void NativeConstruct() override; //Not sure if I need this, but just in case.
private:

	//In seconds
	float FPSUpdateFrequency;
	void UpdateFPS();
};
