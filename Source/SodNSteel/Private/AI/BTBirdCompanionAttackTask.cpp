// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BTBirdCompanionAttackTask.h"
#include "AIController.h"
#include "Actors/BirdCompanion.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTBirdCompanionAttackTask::UBTBirdCompanionAttackTask()
{
	bNotifyTick = true;
	bNotifyTaskFinished = true;
}

EBTNodeResult::Type UBTBirdCompanionAttackTask::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AActor* Target = Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(FName("TargetActor")));
	APawn* Bird = OwnerComp.GetAIOwner()->GetPawn();
	if (!Target || !Bird)
	{
		return EBTNodeResult::Failed;
	}
	TargetActor = Target;
	TargetLocation = Target->GetActorLocation();
	OriginalOrbitLocation = Bird->GetActorLocation();
	bReturning = false;
	ABirdCompanion* Birdy = Cast<ABirdCompanion>(Bird);
	Birdy->DashEffect->Deactivate();
	Birdy->DashEffect->ResetSystem();
	if (Birdy->DashEffect && !Birdy->DashEffect->IsActive())
	{
		Birdy->DashEffect->Activate(true);
	}

	return EBTNodeResult::InProgress;
}

void UBTBirdCompanionAttackTask::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	APawn* Bird = OwnerComp.GetAIOwner()->GetPawn();
	if (!Bird)
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}
	FVector CurrentLocation = Bird->GetActorLocation();
	FVector Destination;
	float speed;
	if (bReturning)
	{
		Destination = OriginalOrbitLocation;
		speed = ReturnSpeed;

	}
	else
	{
		Destination = TargetLocation;
		speed = DashSpeed;
	}
	FVector Interp = FMath::VInterpTo(CurrentLocation, Destination, DeltaSeconds, 3.f);
	Bird->SetActorLocation(Interp);

	FVector Direction = (Destination - CurrentLocation).GetSafeNormal();
	if (!Direction.IsNearlyZero())
	{
		FRotator TargetRot = Direction.Rotation();
		FRotator SmoothRot = FMath::RInterpTo(Bird->GetActorRotation(), TargetRot, DeltaSeconds, 5.f);
		Bird->SetActorRotation(SmoothRot);
	}

	if (FVector::Dist(CurrentLocation, Destination) < StopDistance)
	{
		if (!bReturning)
		{
			bReturning = true;
			if (ABirdCompanion* Birdy = Cast<ABirdCompanion>(Bird))
			{
				if (Birdy->DashEffect && Birdy->DashEffect->IsActive())
				{
					Birdy->DashEffect->Deactivate();
				}
			}
		}
		else
		{
			FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
		}
	}
}

void UBTBirdCompanionAttackTask::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
	TargetActor = nullptr;
	bReturning = false;
}
