// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/BaseRangedAgent.h"
#include "Actors/BaseWeapon.h"
#include "Actors/PlayerAnimInstance.h"
#include "Components/CapsuleComponent.h"
#include "AI/RangedAIController.h"
#include "BrainComponent.h"

ABaseRangedAgent::ABaseRangedAgent()
{
    GetMesh()->SetRelativeRotation(FRotator(0., -90., 0.));
    GetCapsuleComponent()->SetCapsuleRadius(68.f);
    GetCapsuleComponent()->SetCapsuleHalfHeight(100.f);
}

void ABaseRangedAgent::BeginPlay()
{
    Super::BeginPlay();
    Weapon->OnAttackFinished.AddDynamic(this, &ABaseRangedAgent::HandleAttackFinished);
    AnimationInstance->OnDeathEnded.AddDynamic(this, &ABaseRangedAgent::HandleDeathEnded);
}

void ABaseRangedAgent::HandleDeathStart(float NewValue, float MaxValue)
{
    Super::HandleDeathStart(NewValue, MaxValue);
    ARangedAIController* AIController = Cast<ARangedAIController>(GetController());
    if (AIController) {
        AIController->GetBrainComponent()->StopLogic("Dead");
    }
}

void ABaseRangedAgent::RangedEnemyAttack()
{
    Weapon->Attack();
}

void ABaseRangedAgent::HandleAttackFinished()
{
    APawn* Pawn = this;
    FAIMessage::Send(Pawn, FAIMessage(ActionFinishedMessage, this, true));
}

void ABaseRangedAgent::CallAttackAnimation()
{
    AnimationInstance->RangedAttackAnimation();
}

void ABaseRangedAgent::HandleDeathEnded()
{
    if (DropItems.Num() > 0) {
        int32 RandomIndex = FMath::RandRange(0, DropItems.Num() - 1);
        ADropSystemUtility::SpawnDrop(DropItems[RandomIndex], DropChance, GetActorLocation(), DropRadius);
    }
    K2_DestroyActor();
}

