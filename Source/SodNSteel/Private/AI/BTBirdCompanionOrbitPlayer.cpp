// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BTBirdCompanionOrbitPlayer.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Pawn.h"

UBTBirdCompanionOrbitPlayer::UBTBirdCompanionOrbitPlayer()
{
	bNotifyTick = true;
	bNotifyTaskFinished = true;
}

EBTNodeResult::Type UBTBirdCompanionOrbitPlayer::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	return EBTNodeResult::InProgress;
}

void UBTBirdCompanionOrbitPlayer::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{

    UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();

    AActor* PlayerActor = Cast<AActor>(BlackboardComp->GetValueAsObject(PlayerActorKey.SelectedKeyName));

    APawn* ControlledPawn = OwnerComp.GetAIOwner()->GetPawn();

    if (!BlackboardComp || !PlayerActor || !ControlledPawn)
    {
        return;
    }

    FVector CurrentLocation = ControlledPawn->GetActorLocation();

    CurrentAngle += OrbitSpeed * DeltaSeconds;
    if (CurrentAngle > 2 * PI) CurrentAngle -= 2 * PI;

    FVector OrbitCenter = FVector(PlayerActor->GetActorLocation().X, PlayerActor->GetActorLocation().Y, OrbitHeight);

    FVector Offset;
    Offset.X = FMath::Cos(CurrentAngle) * OrbitRadius;
    Offset.Y = FMath::Sin(CurrentAngle) * OrbitRadius;
    Offset.Z = 0.f;

    FVector TargetLocation = OrbitCenter + Offset;

    FVector FlatCurrent = FVector(CurrentLocation.X, CurrentLocation.Y, 0.f);
    FVector FlatTarget = FVector(TargetLocation.X, TargetLocation.Y, 0.f);

    FVector FlatInterp = FMath::VInterpTo(FlatCurrent, FlatTarget, DeltaSeconds, 3.f);
    FVector NewLocation = FVector(FlatInterp.X, FlatInterp.Y, OrbitHeight); 

    ControlledPawn->SetActorLocation(NewLocation);

    FVector MoveDirection;
    MoveDirection.X = -FMath::Sin(CurrentAngle); 
    MoveDirection.Y = FMath::Cos(CurrentAngle);
    MoveDirection.Z = 0.f;

    if (!MoveDirection.IsNearlyZero())
    {
        FRotator TargetRotation = MoveDirection.Rotation();
        FRotator CurrentRotation = ControlledPawn->GetActorRotation();

        TargetRotation.Pitch = 0.f;
        TargetRotation.Roll = 0.f;

        FRotator SmoothedRotation = FMath::RInterpTo(CurrentRotation, TargetRotation, DeltaSeconds, 5.f);
        ControlledPawn->SetActorRotation(SmoothedRotation);
    }
}

void UBTBirdCompanionOrbitPlayer::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
	CurrentAngle = 0.f;
}
