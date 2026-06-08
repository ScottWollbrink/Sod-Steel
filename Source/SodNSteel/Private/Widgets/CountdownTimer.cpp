// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/CountdownTimer.h"
#include "Components/TextBlock.h"
#include "Utility/SNSGameInstance.h"
#include "Actors/AchievementSubsystem.h"

void UCountdownTimer::NativePreConstruct()
{
}

void UCountdownTimer::NativeConstruct()
{
	Super::NativeConstruct();
	MaxTime = 0;
	CurrentTime = 480;
	SetCurrentTime(CurrentTime);
	if (USNSGameInstance* GI = Cast<USNSGameInstance>(GetGameInstance()))
	{
		GameInstance = GI;

		
		if (UAchievementSubsystem* AchievementSystem = GetGameInstance()->GetSubsystem<UAchievementSubsystem>())
		{
			AchievementSystem->StartNoDamageTracking();
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("GameInstance is invalid!"));
	}
}

void UCountdownTimer::SetCurrentTime(float Time)
{
	if (Time > 0)
	{
		if (Time > MaxTime)
		{
			MaxTime = Time;
			HalfMaxTime = MaxTime / 2;
			//UE_LOG(LogTemp, Warning, TEXT("MaxTime is %f"), MaxTime);
		}

		//Not using Kismet libraries...
		FString TimeString;
		if (Time / 60.f >= 1.f)
		{
			int Minutes = FMath::FloorToInt(Time / 60.f);
			int Seconds = FMath::FloorToInt(Time - (Minutes * 60.f));
			TimeString = FString::Printf(TEXT("%02d:%02d"), Minutes, Seconds);
		}
		else
		{
			TimeString = FString::FromInt(Time); //testing
		}
		TimerText->SetText(FText::AsCultureInvariant(TimeString));

		if (UseRainbowColor)
		{
			SetTextColorRainbow(Time, RainbowSpeed);
		}
		else
		{
			SetTextColor(Time);
		}
	}
}

void UCountdownTimer::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	if (bIsActive && !GameInstance->IsGamePaused)
	{
		CurrentTime -= InDeltaTime;
		SetCurrentTime(CurrentTime);

		
		if (UAchievementSubsystem* AchievementSystem = GetGameInstance()->GetSubsystem<UAchievementSubsystem>())
		{
			AchievementSystem->UpdateNoDamageTimer(InDeltaTime);
		}

		if (CurrentTime <= 0.f && !bHasExpired)
		{
			bHasExpired = true;
			OnCountdownExpired.Broadcast();
		}
	}
}

void UCountdownTimer::SetTextColor(float Time)
{
	FLinearColor InterpColor;
	if (Time > HalfMaxTime)
	{
		float Ratio = 1.f - ((Time - HalfMaxTime) / HalfMaxTime);
		InterpColor = FLinearColor::LerpUsingHSV(StartColor, HalfwayColor, Ratio); //scuffed math
		//UE_LOG(LogTemp, Warning, TEXT("Ratio is %f"), Ratio)
	}
	else
	{
		float Ratio = 1.f - (Time / HalfMaxTime);
		InterpColor = FLinearColor::LerpUsingHSV(HalfwayColor, EndColor, Ratio);
		//UE_LOG(LogTemp, Warning, TEXT("Below Half Ratio is %f"), Ratio)
	}
	TimerText->SetColorAndOpacity(FSlateColor(InterpColor));
}

void UCountdownTimer::SetTextColorRainbow(float Time, float Speed)
{
	FLinearColor InterpColor = FLinearColor::LerpUsingHSV(StartColor, EndColor, Time * Speed);
	TimerText->SetColorAndOpacity(FSlateColor(InterpColor));
}

bool UCountdownTimer::IsActive()
{
	return bIsActive;
}

void UCountdownTimer::SetbIsactive()
{
	bIsActive = true;
}
