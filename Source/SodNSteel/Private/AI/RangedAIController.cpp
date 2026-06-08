// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/RangedAIController.h"

void ARangedAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	RunBehaviorTree(BehaviorTree);
}
