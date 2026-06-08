// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "Actors/BaseCharacter.h"
#include "Interface/RangedAgentInterface.h"
#include "Actors/DropSystemUtility.h"
#include "BaseRangedAgent.generated.h"

/**
 *
 */
UCLASS()
class SODNSTEEL_API ABaseRangedAgent : public ABaseCharacter,
    public IRangedAgentInterface
{
    GENERATED_BODY()

protected:
    ABaseRangedAgent();
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Variables|Messages")
    FName ActionFinishedMessage;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Drops")
    TArray<TSubclassOf<AActor>> DropItems;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Drops", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float DropChance = 0.5f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Drops")
    float DropRadius = 100.0f;

    virtual void HandleDeathStart(float NewValue, float MaxValue);

    //----------------------------------------------------------------------//
    // IRangedAgentInterface
    //----------------------------------------------------------------------//
    virtual void RangedEnemyAttack() override;

private:
    UFUNCTION()
    void HandleAttackFinished();

    virtual void CallAttackAnimation() override;

    UFUNCTION()
    void HandleDeathEnded();
};