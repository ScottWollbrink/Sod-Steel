// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/BaseWeapon.h"
#include "BaseRangedWeapon.generated.h"

class ABaseProjectile;
/**
 * 
 */
UCLASS()
class SODNSTEEL_API ABaseRangedWeapon : public ABaseWeapon
{
	GENERATED_BODY()

public:

	virtual void Attack() override;

	UFUNCTION()
	void FireRangedAttack();
protected:

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	APawn* Pawn = nullptr;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<ABaseProjectile> ProjectileClass;

private:

	virtual void HandleOverLap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) override;
};
