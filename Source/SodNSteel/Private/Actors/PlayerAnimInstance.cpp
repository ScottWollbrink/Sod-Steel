// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/PlayerAnimInstance.h"
#include "KismetAnimationLibrary.h"

void UPlayerAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
    Super::NativeUpdateAnimation(DeltaSeconds);

    APawn* Pawn = TryGetPawnOwner();

    if (Pawn)
    {
        FVector ReturnValue = Pawn->GetVelocity(); 
        FRotator Rotation = Pawn->GetActorRotation(); 
        float Dir = CalculateDirection(ReturnValue, Rotation); 
        Velocity = ReturnValue.Size(); 
        Direction = Dir; 


    }
    else
    {

        PreviewWindowUpdate();  
    }
}

void UPlayerAnimInstance::AttackAnimation()
{
    if (SlashAssets[0]) {
         PlaySlotAnimationAsDynamicMontage(SlashAssets[0], ActionSlotName);
    }
}

void UPlayerAnimInstance::DeathAnimation()
{
    CurrentDeathAnimation = DeathAssets[FMath::RandRange(0, DeathAssets.Num() - 1)];
    FTimerHandle Handle;
    GetWorld()->GetTimerManager().SetTimer(Handle, this, &UPlayerAnimInstance::DeathEnded, CurrentDeathAnimation->GetPlayLength(), false);
}

void UPlayerAnimInstance::RangedAttackAnimation()
{
    if (RangedAttackAsset) {
        PlaySlotAnimationAsDynamicMontage(RangedAttackAsset, ActionSlotName);
    }
}

void UPlayerAnimInstance::MagicAttackAnimation()
{
    if (MagicAttackAsset) {
        PlaySlotAnimationAsDynamicMontage(MagicAttackAsset, ActionSlotName);
    }
}

void UPlayerAnimInstance::BossRingAttackTellograph()
{
    if (RingAttackAsset) {
        PlaySlotAnimationAsDynamicMontage(RingAttackAsset, ActionSlotName);
    }
}

void UPlayerAnimInstance::PreviewWindowUpdate_Implementation()
{
    if (bTriggerPreviewUpdate)
    {
        if (RingAttackAsset) {
            PlaySlotAnimationAsDynamicMontage(RingAttackAsset, ActionSlotName);
        }
    }
}

void UPlayerAnimInstance::DeathEnded()
{
    OnDeathEnded.Broadcast();
}
