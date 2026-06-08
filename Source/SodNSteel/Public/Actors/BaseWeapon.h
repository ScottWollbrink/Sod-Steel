// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseWeapon.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FWeaponAction);

class USoundBase;

UCLASS()
class SODNSTEEL_API ABaseWeapon : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABaseWeapon();

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = Deligate)
	FWeaponAction OnAttack;

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = Deligate)
	FWeaponAction OnAttackFinished;

	UFUNCTION(BlueprintCallable)
	virtual void Attack();

	void OwnerDied();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Variables|Damage")
	float Damage;

	
	UFUNCTION(BlueprintCallable, Category = "Weapon|Boost")
	void ApplyDamageBoost(float BoostMultiplier, float Duration);

	
	UFUNCTION(BlueprintPure, Category = "Weapon|Damage")
	float GetCurrentDamage() const;

	UFUNCTION()
	void InitalSwingStopped();

protected:
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	class UStaticMeshComponent* Mesh;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Variables|ResetTime")
	float ResetTime;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Variables|Audio")
	USoundBase* WeaponSound;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable)
	void AttackStopped();

	UFUNCTION(BlueprintPure, BlueprintCallable)
	bool CanAttack() const;

private:
	bool AttackHappening;
	//Used for inital swing of weapon to turn off collision when out of inital swing
	bool CanDamage;
	bool Alive = true;
	AController* OwnerController;

	
	float BaseDamage;
	float CurrentBoostMultiplier = 1.0f;
	FTimerHandle BoostTimerHandle;

	UFUNCTION()
	void EndDamageBoost();


	UFUNCTION()
	virtual void HandleOverLap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
