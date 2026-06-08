// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTBirdCompanionOrbitPlayer.generated.h"

/**
 * 
 */
UCLASS()
class SODNSTEEL_API UBTBirdCompanionOrbitPlayer : public UBTTaskNode
{
	GENERATED_BODY()
public:
    UBTBirdCompanionOrbitPlayer();

    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
    virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
    virtual void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;

protected:
    UPROPERTY(EditAnywhere, Category = "Blackboard")
    FBlackboardKeySelector PlayerActorKey;

    UPROPERTY(EditAnywhere, Category = "Orbit")
    float OrbitRadius = 125.f;

    UPROPERTY(EditAnywhere, Category = "Orbit")
    float OrbitHeight = -500.f;

    UPROPERTY(EditAnywhere, Category = "Orbit")
    float OrbitSpeed = 2.0f; 

private:
    float CurrentAngle = 0.f;

};
