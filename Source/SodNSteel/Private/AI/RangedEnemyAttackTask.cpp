// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/RangedEnemyAttackTask.h"
#include "AIController.h"
#include "Interface/RangedAgentInterface.h"

EBTNodeResult::Type URangedEnemyAttackTask::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	APawn* Pawn = OwnerComp.GetAIOwner()->GetPawn();

	IRangedAgentInterface* interface = Cast<IRangedAgentInterface>(Pawn);

	if (interface) {
		interface->RangedEnemyAttack();
		WaitForMessage(OwnerComp, MessageName);
		return EBTNodeResult::InProgress;
	}
	return EBTNodeResult::Failed;
}
