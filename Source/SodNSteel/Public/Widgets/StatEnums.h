#pragma once
#include "CoreMinimal.h"  
#include "StatEnums.generated.h"

UENUM(BlueprintType)
enum class ESNSStatType : uint8
{
    HealthMax           UMETA(DisplayName = "Max Health"), 
    StaminaMax          UMETA(DisplayName = "Max Stamina"),
    MoveSpeed           UMETA(DisplayName = "Movement Speed"),
    Armor               UMETA(DisplayName = "Armor"),
    HealthRegen         UMETA(DisplayName = "Health Regen"),
    StaminaRegen        UMETA(DisplayName = "Stamina Regen"),
    AttackSpeed         UMETA(DisplayName = "Attack Speed"),
    AbilityCooldown     UMETA(DisplayName = "Ability Cooldown"),
    AbilityCost         UMETA(DisplayName = "Ability Cost"),
    DamageBonus         UMETA(DisplayName = "Damage Bonus"),
    CritChance          UMETA(DisplayName = "Crit Chance"),
    CritDamage          UMETA(DisplayName = "Crit Damage"),
    BlockStaminaCost    UMETA(DisplayName = "Block Stamina Cost"),
    DashCooldown        UMETA(DisplayName = "Dash Cooldown"),
    LifeSteal           UMETA(DisplayName = "Life Steal"),
    DamageReduction     UMETA(DisplayName = "Damage Reduction"),
    PickupRadius        UMETA(DisplayName = "Pick-up Radius")
};

UENUM(BlueprintType)
enum class EModOp : uint8 { Add, Multiply };

USTRUCT(BlueprintType)
struct FStatModifier
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly) ESNSStatType Stat = ESNSStatType::HealthMax;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) EModOp    Operation = EModOp::Add;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float     Value = 0.f;
};
