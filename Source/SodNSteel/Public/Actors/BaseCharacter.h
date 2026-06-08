// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BaseCharacter.generated.h"

class UChildActorComponent;
class ABaseWeapon;
class UPlayerAnimInstance;
class UStatComponent;
class UNiagaraSystem;
class UNiagaraComponent;

UCLASS(Abstract)
class SODNSTEEL_API ABaseCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABaseCharacter();
	UFUNCTION(BlueprintCallable)
	UStatComponent* GetStatComponent() const;
	bool getIsEnemy() const;

	UFUNCTION()
	virtual void CallAttackAnimation();

	UNiagaraComponent* FireParticleComponent;
	UNiagaraComponent* SlowParticleComponent;

	void TurnOnFireParticle();
	void TurnOffFireParticle();
	
	void TurnOnSlowParticle();
	void TurnOffSlowParticle();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable)
	virtual void HandleDeathStart(float NewValue, float MaxValue);


	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Variables|Components")
	UStatComponent* StatComponent;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Variables|Components")
	UChildActorComponent* WeaponChildActor;

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	TSubclassOf<ABaseWeapon> WeaponClass;

	UPROPERTY(BlueprintReadWrite, VisibleAnywhere)
	ABaseWeapon* Weapon;

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	UPlayerAnimInstance* AnimationInstance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	bool bIsEnemy = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effects|Particles")
	UNiagaraSystem* FireParticleSystem;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effects|Particles")
	UNiagaraSystem* SlowParticleSystem;


private:

};
