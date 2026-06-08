// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BirdCompanionAIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Actors/BaseCharacter.h"
#include "GameFramework/PlayerController.h"

ABirdCompanionAIController::ABirdCompanionAIController()
{
    AIPerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>("AIPerceptionComp");
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>("SightConfig");
	ConfigureSight();

	SetPerceptionComponent(*AIPerceptionComp);
	AIPerceptionComp->SetDominantSense(SightConfig->GetSenseImplementation());
	AIPerceptionComp->OnTargetPerceptionUpdated.AddDynamic(this, &ABirdCompanionAIController::HandlePerception);
	AIPerceptionComp->ConfigureSense(*SightConfig);
}

void ABirdCompanionAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    if (BehaviorTree)
    {
        UBlackboardComponent* LocalBlackboard = nullptr;
        if (UseBlackboard(BehaviorTree->BlackboardAsset, LocalBlackboard))
        {
            RunBehaviorTree(BehaviorTree);
            Blackboard = LocalBlackboard;

            GetWorld()->GetTimerManager().SetTimerForNextTick(this, &ABirdCompanionAIController::SetPlayerInBlackboard);
        }
    }
}

void ABirdCompanionAIController::SetPlayerInBlackboard()
{
	AActor* Player = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (Player && Blackboard)
	{
		Blackboard->SetValueAsObject(FName("Player"), Player);
	}
}

void ABirdCompanionAIController::HandlePerception(AActor* Actor, FAIStimulus const Stimulus)
{
    if (!Blackboard || !Actor)
        return;

    ABaseCharacter* BaseChar = Cast<ABaseCharacter>(Actor); 
    if (!BaseChar || !BaseChar->getIsEnemy()) 
        return;

    if (Stimulus.WasSuccessfullySensed()) 
    {
        if (!Blackboard->GetValueAsObject(FName("TargetActor"))) 
        {
            Blackboard->SetValueAsObject(FName("TargetActor"), Actor); 
        }
    }
    else
    {
        if (Blackboard->GetValueAsObject(FName("TargetActor")) == Actor) 
        {
            Blackboard->ClearValue(FName("TargetActor")); 
        }
    }
}

void ABirdCompanionAIController::ConfigureSight()
{
    if (SightConfig)
    {
        SightConfig->SightRadius = 900.0f; 
        SightConfig->LoseSightRadius = 1100.0f; 
        SightConfig->PeripheralVisionAngleDegrees = 40.0f; 
        SightConfig->AutoSuccessRangeFromLastSeenLocation = -1.0f; 
        SightConfig->DetectionByAffiliation.bDetectEnemies = false; 
        SightConfig->DetectionByAffiliation.bDetectNeutrals = true; 
        SightConfig->DetectionByAffiliation.bDetectFriendlies = false; 
        SightConfig->AutoSuccessRangeFromLastSeenLocation = 600.0f; 
    }
}
