// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Actors/AchievementSubsystem.h"
#include "SNSSaveGame.generated.h"
/**
 * 
 */
UCLASS()
class SODNSTEEL_API USNSSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
    
    USNSSaveGame();

    // Saved achievements
    UPROPERTY(BlueprintReadWrite)
    TArray<FAchievementData> SavedAchievements;

    UPROPERTY(VisibleAnywhere, Category = Basic)
    int32 SavedCurrency = 0;

    UPROPERTY(VisibleAnywhere, Category = Basic)
    TMap<FName, int32> SavedLevels;

    UPROPERTY(VisibleAnywhere, Category = Basic)
    FName SavedWeapon;

    UPROPERTY()
    float MaxHealth;

    UPROPERTY()
    float CurrentStamina;

    UPROPERTY()
    float MaxStamina;

    UPROPERTY()
    float MovementSpeed;

    UPROPERTY()
    float Armor;

    UPROPERTY()
    float AttackSpeedMult;

    UPROPERTY()
    float AbilityCDMult;

    UPROPERTY()
    float AbilityCostMult;

    UPROPERTY()
    float DamageBonus;

    UPROPERTY()
    float CritChance;

    UPROPERTY()
    float CritDamageMult;

    UPROPERTY()
    float DamageReductionPercent;

    UPROPERTY()
    float HealthRegenRate;

    UPROPERTY()
    float StaminaRegenRate;

    UPROPERTY()
    float LifeStealPercent;

    UPROPERTY()
    float BlockStaminaCostMult;

    UPROPERTY()
    float DashCDMult;

    UPROPERTY()
    float PickupRadius;

    // Add other save game properties here as needed
};
	

