// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BossRingAttackTask.h"
#include "AIController.h"
#include "Interface/MeleeAgentInterface.h"

EBTNodeResult::Type UBossRingAttackTask::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	APawn* Pawn = OwnerComp.GetAIOwner()->GetPawn();

	IMeleeAgentInterface* interface = Cast<IMeleeAgentInterface>(Pawn);

	if (interface) {
		interface->ProjectileRingAttack();
		return EBTNodeResult::Succeeded;
	}
	return EBTNodeResult::Failed;
}
