// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CheatManager.h"
#include "SNSCheatManager.generated.h"

UCLASS()
class SODNSTEEL_API USNSCheatManager : public UCheatManager
{
    GENERATED_BODY()

public:
    UFUNCTION(exec)  void ToggleGod();

    UFUNCTION(exec)  void RefillHealth();

    UFUNCTION(exec)  void ToggleFPS();

    UFUNCTION(exec)  void AddCurrency();

    UFUNCTION(exec)  void EquipDefaultWeapon();

    UFUNCTION(exec)  void EquipGlowingMeleeWeapon();

    bool IsGodMode() const { return bGodMode; }

private:
    bool bGodMode = false;
    bool bShowFPS = false;
    int CurrencyToAdd = 9999;
};