// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/BaseMeleeAgent.h"
#include "BossMeleeAgent.generated.h"

class ABaseProjectile;
class USoundBase;

/**
 * 
 */
UCLASS()
class SODNSTEEL_API ABossMeleeAgent : public ABaseMeleeAgent
{
	GENERATED_BODY()

public:
	//----------------------------------------------------------------------//
	// IMeleeAgentInterface
	//----------------------------------------------------------------------//
	virtual void ProjectileRingAttack() override;
protected:
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Boss|Projectile")
	TSubclassOf<ABaseProjectile> ProjectileClass;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Boss|Projectile")
	float RingAttackDamage;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Variables|Audio")
	USoundBase* CastSound;

	void PerformRingAttack();

	
};
