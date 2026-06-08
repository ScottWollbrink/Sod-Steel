// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/MeleeAIController.h"

void AMeleeAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	RunBehaviorTree(BehaviorTree);
}
