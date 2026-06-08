// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "BirdCompanionAIController.generated.h"

/**
 *
 */
UCLASS()
class SODNSTEEL_API ABirdCompanionAIController : public AAIController
{
	GENERATED_BODY()
public:
	ABirdCompanionAIController();
protected:
	virtual void OnPossess(APawn* InPawn) override;
	void SetPlayerInBlackboard();
	UFUNCTION()
	void HandlePerception(AActor* Actor, FAIStimulus const Stimulus);

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "AI|BehaviorTree")
	UBehaviorTree* BehaviorTree;

private:
	UPROPERTY(VisibleAnywhere, Category = "AI")
	UAIPerceptionComponent* AIPerceptionComp;

	UPROPERTY(VisibleAnywhere, Category = "AI")
	UAISenseConfig_Sight* SightConfig;

	void ConfigureSight();
};
