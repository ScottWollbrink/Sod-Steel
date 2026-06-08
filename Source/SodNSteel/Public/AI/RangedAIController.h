// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "RangedAIController.generated.h"

/**
 * 
 */
UCLASS()
class SODNSTEEL_API ARangedAIController : public AAIController
{
	GENERATED_BODY()
protected:
	virtual void OnPossess(APawn* InPawn) override;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "AI|BehaviorTree")
	UBehaviorTree* BehaviorTree;
};
