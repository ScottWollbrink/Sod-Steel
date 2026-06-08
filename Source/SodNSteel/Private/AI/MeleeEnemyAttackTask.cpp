// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/MeleeEnemyAttackTask.h"
#include "AIController.h"
#include "Interface/MeleeAgentInterface.h"

EBTNodeResult::Type UMeleeEnemyAttackTask::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	APawn* Pawn = OwnerComp.GetAIOwner()->GetPawn();

	IMeleeAgentInterface* interface = Cast<IMeleeAgentInterface>(Pawn);

	if (interface) {
		interface->MeleeEnemyAttack();
		WaitForMessage(OwnerComp, MessageName);
		return EBTNodeResult::InProgress;
	}
	return EBTNodeResult::Failed;
}
