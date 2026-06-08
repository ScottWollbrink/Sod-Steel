// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "RangedEnemyAttackTask.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class SODNSTEEL_API URangedEnemyAttackTask : public UBTTaskNode
{
	GENERATED_BODY()
protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Components")
	FName MessageName;
};
