// Fill out your copyright notice in the Description page of Project Settings.

#include "Actors/Damage_Trap.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Actors/BasePlayer.h"
#include "Actors/StatComponent.h"
#include "TimerManager.h"


ADamage_Trap::ADamage_Trap()
{
	
	PrimaryActorTick.bCanEverTick = true;

	
	DamageCollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("DamageCollisionSphere"));
	RootComponent = DamageCollisionSphere;
	DamageCollisionSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	DamageCollisionSphere->SetSphereRadius(100.0f);

	
	TriggerCollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("TriggerCollisionSphere"));
	TriggerCollisionSphere->SetupAttachment(RootComponent);
	TriggerCollisionSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	TriggerRadius = 300.0f;
	TriggerCollisionSphere->SetSphereRadius(TriggerRadius);


	TrapMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TrapMesh"));
	TrapMesh->SetupAttachment(RootComponent);
	TrapMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);


	bIsActive = true;
	bCanDamage = true;
	DamageAmount = 10.0f;
	DamageCooldown = 1.0f; 
}


void ADamage_Trap::BeginPlay()
{
	Super::BeginPlay();

	
	DamageCollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &ADamage_Trap::OnTrapTriggered);
	TriggerCollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &ADamage_Trap::OnPlayerEnterTrigger);
	TriggerCollisionSphere->OnComponentEndOverlap.AddDynamic(this, &ADamage_Trap::OnPlayerExitTrigger);

	
	TrapMesh->SetVisibility(true);
}

void ADamage_Trap::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ADamage_Trap::OnTrapTriggered(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	
	if (bIsActive && bCanDamage)
	{
		ABasePlayer* Player = Cast<ABasePlayer>(OtherActor);
		if (Player)
		{
			ApplyDamage(Player);

		
			bCanDamage = false;
			GetWorldTimerManager().SetTimer(DamageCooldownTimer, this, &ADamage_Trap::ResetDamageCooldown, DamageCooldown, false);
		}
	}
}

void ADamage_Trap::OnPlayerEnterTrigger(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ABasePlayer* Player = Cast<ABasePlayer>(OtherActor);
	if (Player && bIsActive)
	{
		
		TrapMesh->SetVisibility(true);
	}
}

void ADamage_Trap::OnPlayerExitTrigger(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ABasePlayer* Player = Cast<ABasePlayer>(OtherActor);
	if (Player)
	{
		
		TrapMesh->SetVisibility(false);
	}
}

void ADamage_Trap::ApplyDamage_Implementation(ABasePlayer* Player)
{
	if (DamageAmount > 0 && Player)
	{
		UStatComponent* PlayerStats = Player->FindComponentByClass<UStatComponent>();
		if (PlayerStats)
		{
			PlayerStats->CurrentHealth = FMath::Clamp(PlayerStats->CurrentHealth - DamageAmount, 0.f, PlayerStats->MaxHealth);
			PlayerStats->BroadcastHealth();
		}
	}
}

void ADamage_Trap::ResetDamageCooldown()
{
	bCanDamage = true;
}

bool ADamage_Trap::IsActive() const
{
	return bIsActive;
}

void ADamage_Trap::SetActive(bool NewActiveState)
{
	bIsActive = NewActiveState;
	DamageCollisionSphere->SetCollisionEnabled(bIsActive ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
	TriggerCollisionSphere->SetCollisionEnabled(bIsActive ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);


	if (!bIsActive)
	{
		TrapMesh->SetVisibility(false);
	}
}

