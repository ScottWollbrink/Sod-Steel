// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/BossMeleeAgent.h"
#include "Actors/BaseProjectile.h"
#include "Actors/PlayerAnimInstance.h"
#include "Sound/SoundBase.h"
#include "Kismet/GameplayStatics.h"

void ABossMeleeAgent::ProjectileRingAttack()
{
    AnimationInstance->BossRingAttackTellograph();
    //set a timer needs to be replaced with anim notify
    FTimerHandle Handle;
    GetWorld()->GetTimerManager().SetTimer(Handle, this, &ABossMeleeAgent::PerformRingAttack, 1.5f, false);
}

void ABossMeleeAgent::PerformRingAttack()
{
    UGameplayStatics::PlaySoundAtLocation(this, CastSound, GetActorLocation());
    FActorSpawnParameters Params;
    Params.Owner = this;
    Params.Instigator = this;

    FVector Center = GetActorLocation();

    for (int i = 0; i < 8; ++i) {
        // Calculate angle in radians
        float AngleDeg = i * 45.0f; // 360 / 8 = 45 degrees
        float AngleRad = FMath::DegreesToRadians(AngleDeg);

        // Direction vector in X-Y plane
        FVector Direction = FVector(FMath::Cos(AngleRad), FMath::Sin(AngleRad), 0.0f);

        // Calculate rotation from direction
        FRotator SpawnRotation = Direction.Rotation();

        // Spawn the projectile
        ABaseProjectile* Projectile = GetWorld()->SpawnActor<ABaseProjectile>(
            ProjectileClass,
            Center,
            SpawnRotation,
            Params
        );

        if (Projectile) {
            Projectile->SetDamage(RingAttackDamage);
        }
    }
}
