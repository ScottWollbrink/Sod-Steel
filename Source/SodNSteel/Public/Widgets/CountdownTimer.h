// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CountdownTimer.generated.h"

/**
 * 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCountdownExpired);

UCLASS()
class SODNSTEEL_API UCountdownTimer : public UUserWidget
{
	GENERATED_BODY()

public:

	UFUNCTION()
	//Time is in seconds
	void SetCurrentTime(float Time);
	//JUST FOR TESTING! REMOVE WHEN DONE
	void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(BlueprintAssignable, Category = "Timer")
	FOnCountdownExpired OnCountdownExpired;

	UFUNCTION(BlueprintCallable, Category = "Timer")
	float GetCurrentTime() const { return CurrentTime; }
	void SetbIsactive(); 
	UFUNCTION(BlueprintCallable)
	bool IsActive(); 
protected:

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UTextBlock* TimerText;
	UPROPERTY(BlueprintReadOnly, EditInstanceOnly)
	FLinearColor StartColor;
	UPROPERTY(BlueprintReadOnly, EditInstanceOnly)
	FLinearColor HalfwayColor;
	UPROPERTY(BlueprintReadOnly, EditInstanceOnly)
	FLinearColor EndColor;
	UPROPERTY(BlueprintReadOnly, EditInstanceOnly)
	bool UseRainbowColor;
	UPROPERTY(BlueprintReadOnly, EditInstanceOnly)
	float RainbowSpeed;
	
	void NativePreConstruct() override;
	void NativeConstruct() override;
private:
	float MaxTime;
	float HalfMaxTime;
	float CurrentTime;

	bool bHasExpired = false;
	bool bIsActive = false;
	class USNSGameInstance* GameInstance;

	void SetTextColor(float CurrentTime);
	void SetTextColorRainbow(float Time, float Speed);
	
	
};
