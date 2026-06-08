
#pragma once

#include "CoreMinimal.h"
#include "Actors/BaseCharacter.h"
#include "Interface/MeleeAgentInterface.h"
#include "Actors/DropSystemUtility.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "TimerManager.h"
#include "BaseMeleeAgent.generated.h"

/**
 *
 */
UCLASS()
class SODNSTEEL_API ABaseMeleeAgent : public ABaseCharacter,
    public IMeleeAgentInterface
{
    GENERATED_BODY()

protected:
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

public:
    ABaseMeleeAgent();

    //----------------------------------------------------------------------//
    // IMeleeAgentInterface
    //----------------------------------------------------------------------//
    virtual void MeleeEnemyAttack() override;

    virtual float TakeDamage(float DamageAmount,
        struct FDamageEvent const& DamageEvent,
        class AController* EventInstigator,
        AActor* DamageCauser) override;

private:
    UFUNCTION()
    void HandleAttackFinished();

    UFUNCTION()
    void HandleDeathEnded();

    TArray<UMaterialInstanceDynamic*> FlashMats;  
    FTimerHandle                      FlashTimer; 
    void ResetFlash();
};