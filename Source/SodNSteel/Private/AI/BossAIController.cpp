// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BossAIController.h"

void ABossAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	RunBehaviorTree(BehaviorTree);
}
