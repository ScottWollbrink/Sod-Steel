// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"

#include "Widgets/StatEnums.h"
#include "SkillNode.generated.h"


USTRUCT(BlueprintType)
struct FSkillLevel
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TArray<FStatModifier> Modifiers;
};

//DECLARE_DYNAMIC_MULTICAST_DELEGATE(FUnlockDelegate);

UCLASS(BlueprintType)
class SODNSTEEL_API USkillNode : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    //FUnlockDelegate OnUnlocked;

    UPROPERTY(EditDefaultsOnly)  FName  Id;
    UPROPERTY(EditDefaultsOnly)  FText  DisplayName;
    UPROPERTY(EditDefaultsOnly, meta = (MultiLine)) FText Description;
    UPROPERTY(EditDefaultsOnly)  UTexture2D* NodeImage = nullptr;
    UPROPERTY(EditDefaultsOnly)  UTexture2D* NodeIconImage = nullptr;

    UPROPERTY(EditDefaultsOnly, meta = (ClampMin = "1", ClampMax = "4"))
    int32 MaxLevel = 1;

    UPROPERTY(EditDefaultsOnly)  TArray<int32> CustomCosts;
    UPROPERTY(EditDefaultsOnly, meta = (EditCondition = "CustomCosts.Num()==0"))
    int32 BaseCost = 10;
    UPROPERTY(EditDefaultsOnly, meta = (EditCondition = "CustomCosts.Num()==0"))
    float CostMultiplier = 2.f;

    UPROPERTY(EditDefaultsOnly)  TArray<USkillNode*> Parents;

    /* ---- Weapon unlock data ---- */
    // Tick this if the node iss onyl a weapon, not a stat upgrade 
    UPROPERTY(EditDefaultsOnly, Category = "Weapon")
    bool bIsWeapon = false;

    //weapon map
    UPROPERTY(EditDefaultsOnly, meta = (EditCondition = "bIsWeapon"))
    FName WeaponKey;

    // Lifetime-kill requirement before this weapon can be bought 
    UPROPERTY(EditDefaultsOnly, meta = (EditCondition = "bIsWeapon", ClampMin = "0"))
    int32 KillRequirement = 0;
  

    /* Level-by-level effects */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    TArray<FSkillLevel> LevelData;      // index == level 

    int32 GetCostForLevel(int32 Level) const;
};
