// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChangeDeligate, float, Ratio);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class SODNSTEEL_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UHealthComponent();

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = Deligate)
	FOnHealthChangeDeligate OnHurt;

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = Deligate)
	FOnHealthChangeDeligate OnDeath;

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = Deligate)
	FOnHealthChangeDeligate OnHeal;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Variable|Health");
	float MaxHealth;

	UFUNCTION()
	void HandleDamage(AActor* DamagedActor, float Damage, const class UDamageType* DamageType, class AController* InstigatedBy, AActor* DamageCauser);

private:
	UPROPERTY(VisibleAnywhere, Category = "Variable|Health")
	float CurrentHealth;
		
};
