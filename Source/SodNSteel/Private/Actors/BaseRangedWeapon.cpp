// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/BaseRangedWeapon.h"
#include "Actors/BaseProjectile.h"

void ABaseRangedWeapon::Attack()
{
	Super::Attack();
}

void ABaseRangedWeapon::FireRangedAttack()
{
		FActorSpawnParameters Params;
		Params.Owner = Pawn;
		Params.Instigator = Pawn;
		FVector Forward = Pawn->GetActorForwardVector();
		Forward.Z = 0.f;
		Forward.Normalize();

		FRotator SpawnRotation = Forward.Rotation();
		ABaseProjectile* projectile = GetWorld()->SpawnActor<ABaseProjectile>(ProjectileClass, GetActorLocation(), SpawnRotation, Params);
		projectile->SetDamage(GetCurrentDamage());
		// always set owners of projectiles so that enemies don't damage each other
}

void ABaseRangedWeapon::BeginPlay()
{
	Super::BeginPlay();
	Pawn = Cast<APawn>(GetParentActor());
	if (!Pawn)
	{
		UE_LOG(LogTemp, Log, TEXT("Rifle: Parent is not a pawn"));
	}
}

void ABaseRangedWeapon::HandleOverLap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
}
