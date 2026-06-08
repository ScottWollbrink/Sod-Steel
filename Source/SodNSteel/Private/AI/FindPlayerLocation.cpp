// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/FindPlayerLocation.h"
#include "Kismet/GameplayStatics.h"
#include "BehaviorTree/BlackboardComponent.h"

EBTNodeResult::Type UFindPlayerLocation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UBlackboardComponent* blackBoard = OwnerComp.GetBlackboardComponent();
	blackBoard->SetValueAsObject(ObjectName, UGameplayStatics::GetPlayerController(GetWorld(), 0)->GetPawn());

	return EBTNodeResult::Succeeded;
}
