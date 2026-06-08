// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/PlayerHUD.h"
#include "Components/VerticalBox.h"
#include "Components/ProgressBar.h"
#include "Widgets/CountdownTimer.h"
#include "Components/TextBlock.h"
#include "TimerManager.h"

void UPlayerHUD::NativeConstruct()
{
	Super::NativeConstruct();
	FPSUpdateFrequency = 1;
	UpdateFPS();
	FPSText->SetVisibility(ESlateVisibility::Hidden);
	//Bind countdown delegates 
}

//void UPlayerHUD::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
//{
//	//UE_LOG(LogTemp, Warning, TEXT("FPS is set."));
//	int FPS = FMath::Floor(1.f / InDeltaTime);
//	FPSText->SetText(FText::FromString("FPS: " + FString::FromInt(FPS)));
//}

void UPlayerHUD::SetHealth(float NewValue, float MaxValue)
{
	HealthBar->SetPercent(NewValue / MaxValue);
	//UE_LOG(LogTemp, Warning, TEXT("Current health is %f, Max health is %f"), NewValue, MaxValue);
}

void UPlayerHUD::SetStamina(float NewValue, float MaxValue)
{
	StaminaBar->SetPercent(NewValue / MaxValue);
	//UE_LOG(LogTemp, Warning, TEXT("Current stamina is %f, Max stamina is %f"), NewValue, MaxValue);
}

void UPlayerHUD::SetCurrency(int NewValue)
{
	CurrencyText->SetText(FText::FromString(FString::FromInt(NewValue)));
}

void UPlayerHUD::SetFPSTextVisibility(ESlateVisibility Vis)
{
	FPSText->SetVisibility(Vis);
}

void UPlayerHUD::UpdateFPS()
{
	int FPS = FMath::Floor(1.f / GetWorld()->DeltaRealTimeSeconds);
	FPSText->SetText(FText::FromString("FPS: " + FString::FromInt(FPS)));
	FTimerHandle Timer;
	GetOwningPlayer()->GetWorldTimerManager().SetTimer(Timer, this, &UPlayerHUD::UpdateFPS, FPSUpdateFrequency);
}