// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/HealthComponent.h"

// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;

	// ...
}


// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth;
	this->GetOwner()->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::HandleDamage);

}

void UHealthComponent::HandleDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{

	//check health and call deligated depending on what happened with health 
	if (CurrentHealth > 0.0f)
	{
		if (Damage > 0.0f)
		{
			//subtract damage from current health and set it to where it does not go below 0
			CurrentHealth -= Damage;
			CurrentHealth = FMath::Clamp(CurrentHealth, 0.0f, MaxHealth);
			OnHurt.Broadcast(CurrentHealth / MaxHealth);
		}
		else if (Damage < 0.0f)
		{
			CurrentHealth -= Damage;
			CurrentHealth = FMath::Clamp(CurrentHealth, 0.0f, MaxHealth); 
			OnHeal.Broadcast(CurrentHealth / MaxHealth);
		}
	}
	else
	{
		this->GetOwner()->OnTakeAnyDamage.RemoveDynamic(this, &UHealthComponent::HandleDamage);
		OnDeath.Broadcast(0.0f);
	}
}


