// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/BaseMeleeAgent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Actors/BaseWeapon.h"
#include "BrainComponent.h"
#include "Components/CapsuleComponent.h"
#include "Actors/PlayerAnimInstance.h"
#include "AI/MeleeAIController.h"
#include "Materials/MaterialInstanceDynamic.h"

void ABaseMeleeAgent::BeginPlay()
{
    Super::BeginPlay();

    Weapon->OnAttackFinished.AddDynamic(this, &ABaseMeleeAgent::HandleAttackFinished);
    AnimationInstance->OnDeathEnded.AddDynamic(this, &ABaseMeleeAgent::HandleDeathEnded);

    if (USkeletalMeshComponent* MeshComp = GetMesh())  
    {
        const int32 NumMats = MeshComp->GetNumMaterials();
        FlashMats.Reserve(NumMats);

        for (int32 i = 0; i < NumMats; ++i)
        {
            FlashMats.Add(MeshComp->CreateAndSetMaterialInstanceDynamic(i));
        }
    }
}

float ABaseMeleeAgent::TakeDamage(float Damage,
    FDamageEvent const& Event,
    AController* EventInstigator,  
    AActor* DamageCauser)
{
    const float Actual = Super::TakeDamage(Damage, Event, EventInstigator, DamageCauser);

    for (UMaterialInstanceDynamic* Mat : FlashMats)
    {
        if (Mat)
            Mat->SetScalarParameterValue(TEXT("FlashAmount"), 1.0f);
    }
    GetWorldTimerManager().SetTimer(
        FlashTimer, this, &ABaseMeleeAgent::ResetFlash, 0.15f, false);

    return Actual;
}

void ABaseMeleeAgent::ResetFlash()
{
    for (UMaterialInstanceDynamic* Mat : FlashMats)
    {
        if (Mat)
            Mat->SetScalarParameterValue(TEXT("FlashAmount"), 0.0f);
    }
}


void ABaseMeleeAgent::HandleDeathStart(float NewValue, float MaxValue)
{
    Super::HandleDeathStart(NewValue, MaxValue);
    AMeleeAIController* AIController = Cast<AMeleeAIController>(GetController());
    if (AIController) {
        AIController->GetBrainComponent()->StopLogic("Dead");
    }
}

ABaseMeleeAgent::ABaseMeleeAgent()
{
    GetMesh()->SetRelativeRotation(FRotator(0., -90., 0.));
    GetCapsuleComponent()->SetCapsuleRadius(68.f);
    GetCapsuleComponent()->SetCapsuleHalfHeight(100.f);
}

void ABaseMeleeAgent::MeleeEnemyAttack()
{
    Weapon->Attack();
}

void ABaseMeleeAgent::HandleAttackFinished()
{
    APawn* Pawn = this;
    FAIMessage::Send(Pawn, FAIMessage(ActionFinishedMessage, this, true));
}

void ABaseMeleeAgent::HandleDeathEnded()
{
    if (DropItems.Num() > 0) {
        int32 RandomIndex = FMath::RandRange(0, DropItems.Num() - 1);
        ADropSystemUtility::SpawnDrop(DropItems[RandomIndex], DropChance, GetActorLocation(), DropRadius);
    }
    K2_DestroyActor();
}