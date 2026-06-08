// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTBirdCompanionAttackTask.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class SODNSTEEL_API UBTBirdCompanionAttackTask : public UBTTaskNode
{
	GENERATED_BODY()
public:
	UBTBirdCompanionAttackTask();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
	virtual void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;

protected:
	UPROPERTY(EditAnywhere, Category = "Dash")
	float DashSpeed = 2.f;

	UPROPERTY(EditAnywhere, Category = "Dash")
	float ReturnSpeed = 1.f;

	UPROPERTY(EditAnywhere, Category = "Dash")
	float StopDistance = 0.5f;

private:
	bool bReturning = false;
	FVector OriginalOrbitLocation;
	FVector TargetLocation;
	AActor* TargetActor = nullptr;
};
