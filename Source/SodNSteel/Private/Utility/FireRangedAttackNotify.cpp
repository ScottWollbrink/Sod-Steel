// Fill out your copyright notice in the Description page of Project Settings.


#include "Utility/FireRangedAttackNotify.h"
#include "Actors/PlayerAnimInstance.h"

void UFireRangedAttackNotify::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
}

void UFireRangedAttackNotify::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	PRAGMA_DISABLE_DEPRECATION_WARNINGS
		Notify(MeshComp, Animation);
	PRAGMA_ENABLE_DEPRECATION_WARNINGS
		UPlayerAnimInstance* AnimInstance = Cast<UPlayerAnimInstance>(MeshComp->GetAnimInstance());
	if (AnimInstance) {
		AnimInstance->OnFireRangedAttack.Broadcast();
	}
}
