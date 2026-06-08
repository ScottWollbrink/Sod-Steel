// Fill out your copyright notice in the Description page of Project Settings.

#include "Actors/BaseWeapon.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DamageEvents.h"
#include "../SodNSteel.h"
#include "Sound/SoundBase.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ABaseWeapon::ABaseWeapon()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	SetRootComponent(Mesh);
	Mesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Mesh->SetCollisionObjectType(ECC_WorldDynamic);
	Mesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	Mesh->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	Mesh->SetGenerateOverlapEvents(true);
	Mesh->OnComponentBeginOverlap.AddDynamic(this, &ABaseWeapon::HandleOverLap);
}

// Called when the game starts or when spawned
void ABaseWeapon::BeginPlay()
{
	Super::BeginPlay();

	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (OwnerPawn)
	{
		OwnerController = OwnerPawn->GetController();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Weapon owner is not a pawn."));
	}
	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, [this]() {
		BaseDamage = Damage;
		}, 0.1f, false);
	
}

void ABaseWeapon::Attack()
{
	if (CanAttack()) {
		AttackHappening = true;
		CanDamage = true;
		FTimerHandle Handle;
		GetWorld()->GetTimerManager().SetTimer(Handle, this, &ABaseWeapon::AttackStopped, ResetTime, false);
		if (WeaponSound) {
			float RandomPitch = FMath::FRandRange(0.8f, 1.1f);
			UGameplayStatics::PlaySoundAtLocation(this, WeaponSound, GetActorLocation(), FRotator::ZeroRotator,
				1.6f, //swing volume, yall trying to kill me!
				RandomPitch);
		}
		OnAttack.Broadcast();
	}
}

void ABaseWeapon::OwnerDied()
{
	Alive = false;
}

void ABaseWeapon::AttackStopped()
{
	AttackHappening = false;
	OnAttackFinished.Broadcast();
}

bool ABaseWeapon::CanAttack() const
{
	return !AttackHappening && Alive;
}

void ABaseWeapon::HandleOverLap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (CanDamage && AttackHappening && (OtherActor != GetParentActor())) {
		FDamageEvent damageEvent;
		OtherActor->TakeDamage(GetCurrentDamage(), damageEvent, OwnerController, this);
		 GEngine->AddOnScreenDebugMessage(
        -1,                     // Key (-1 = new message every time)
        2.f,                    // Duration in seconds
        FColor::Red,            // Text color
        FString::Printf(TEXT("Hit Actor: %.2f"), GetCurrentDamage())
    );
	}
}

void ABaseWeapon::ApplyDamageBoost(float BoostMultiplier, float Duration)
{
	
	if (GetWorld()->GetTimerManager().IsTimerActive(BoostTimerHandle))
	{
		GetWorld()->GetTimerManager().ClearTimer(BoostTimerHandle);
	}

	
	CurrentBoostMultiplier = BoostMultiplier;
	Damage = BaseDamage * CurrentBoostMultiplier;

	UE_LOG(LogTemp, Warning, TEXT("Damage Boost Applied: Base Damage: %f, Multiplier: %f, New Damage: %f, Duration: %f"),
		BaseDamage, CurrentBoostMultiplier, Damage, Duration);

	
	GetWorld()->GetTimerManager().SetTimer(BoostTimerHandle, this, &ABaseWeapon::EndDamageBoost, Duration, false);
}

void ABaseWeapon::EndDamageBoost()
{
	
	CurrentBoostMultiplier = 1.0f;
	Damage = BaseDamage;

	UE_LOG(LogTemp, Warning, TEXT("Damage Boost Ended: Damage reset to %f"), Damage);
}

float ABaseWeapon::GetCurrentDamage() const
{
	return Damage;
}

void ABaseWeapon::InitalSwingStopped()
{
	CanDamage = false;
}

