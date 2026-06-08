// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/SwarmingRangedAgent.h"
#include "AIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

ASwarmingRangedAgent::ASwarmingRangedAgent()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 360.f, 0.f);
}

void ASwarmingRangedAgent::BeginPlay()
{
	Super::BeginPlay();

	PlayerActor = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	GetWorld()->GetTimerManager().SetTimer(MoveTimer, this, &ASwarmingRangedAgent::UpdateSwarmDestination, UpdateInterval, true);
	GetWorld()->GetTimerManager().SetTimer(WanderTimer, this, &ASwarmingRangedAgent::UpdatedWanderOffset, 1.5f, true);

	CurrentDirection = GetActorForwardVector();
}

void ASwarmingRangedAgent::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	AddMovementInput(CurrentDirection.GetSafeNormal());
	if (!PlayerActor) return;

	const FVector EnemyLoc = GetActorLocation();
	const FVector PlayerLoc = PlayerActor->GetActorLocation();

	const float DistSq = FVector::DistSquared(EnemyLoc, PlayerLoc);
	if (DistSq > AttackRange * AttackRange)
	{
		if (bIsBeamActive)
		{
			StopBeam();
		}
		return;
	}

	FVector HitLocation;
	if (CanSeePlayer(EnemyLoc, PlayerLoc, HitLocation))
	{
		FireBeam(EnemyLoc, HitLocation);
	}
	else if (bIsBeamActive)
	{
		StopBeam();
	}

}

void ASwarmingRangedAgent::Destroyed()
{
	Super::Destroyed();

	StopBeam();
}


void ASwarmingRangedAgent::FireBeam(const FVector& BeamStart, const FVector& BeamEnd)
{
	if (!AttackFXComponent)
	{
		AttackFXComponent = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			AttackFX,
			BeamStart
		);
	}

	if (AttackFXComponent)
	{
		AttackFXComponent->SetVectorParameter(FName("BeamStart"), BeamStart);
		AttackFXComponent->SetVectorParameter(FName("BeamEnd"), BeamEnd);
	}

	if (!bIsBeamActive)
	{
		bIsBeamActive = true;

		GetWorld()->GetTimerManager().SetTimer(
			DamageTimerHandle,
			this,
			&ASwarmingRangedAgent::ApplyDOT,
			DamageOverTimeRate,
			true
		);
	}
}

void ASwarmingRangedAgent::StopBeam()
{
	if (AttackFXComponent)
	{
		AttackFXComponent->Deactivate();
		AttackFXComponent = nullptr;
	}

	if (bIsBeamActive)
	{
		bIsBeamActive = false;
		GetWorld()->GetTimerManager().ClearTimer(DamageTimerHandle);
	}
}

void ASwarmingRangedAgent::ApplyDOT()
{
	if (PlayerActor)
	{
		UGameplayStatics::ApplyDamage(
			PlayerActor,
			DamageOverTime,
			GetController(),
			this,
			nullptr
		);
	}
}

bool ASwarmingRangedAgent::CanSeePlayer(const FVector& EnemyLoc, const FVector& PlayerLoc, FVector& OutHitLocation)
{
	UE_LOG(LogTemp, Warning, TEXT("Entered CanSeePlayer"));
	
	FHitResult HitResult;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		EnemyLoc,
		PlayerLoc,
		ECC_Visibility,
		Params
	);

	if (bHit && HitResult.GetActor() == PlayerActor)
	{
		OutHitLocation = HitResult.ImpactPoint;
		return true;
	}

	return false;
}


void ASwarmingRangedAgent::UpdateSwarmDestination()
{
	if (!PlayerActor) return;

	FVector FlockOffset = CalculateOffset();

	FVector FinalDirection = FlockOffset;

	float DistanceToPlayer = FVector::Dist(GetActorLocation(), PlayerActor->GetActorLocation());
	if (DistanceToPlayer <= PlayerDetectionRadius)
	{
		FVector ToPlayer = (PlayerActor->GetActorLocation() - GetActorLocation()).GetSafeNormal();
		FinalDirection += ToPlayer * PlayerChaseWeight;
	}

	if (FinalDirection.IsNearlyZero())
	{
		FinalDirection = GetActorForwardVector();
		FinalDirection = FinalDirection.GetSafeNormal();
	}
	else
	{
		FinalDirection = FinalDirection.GetSafeNormal();
	}


	CurrentDirection = FMath::VInterpTo(CurrentDirection, FinalDirection, UpdateInterval, 2.f);
	FVector TargetLocation = GetActorLocation() + CurrentDirection * MoveDistance;
}

FVector ASwarmingRangedAgent::CalculateOffset()
{
	FVector Separation = FVector::ZeroVector;
	FVector Cohesion = FVector::ZeroVector;
	FVector Alignment = FVector::ZeroVector;

	int32 NeighborCount = 0;

	FCollisionShape Sphere = FCollisionShape::MakeSphere(FlockingRadius);
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	TArray<FOverlapResult> Results;
	if (GetWorld()->OverlapMultiByChannel(Results, GetActorLocation(), FQuat::Identity, ECC_Pawn, Sphere, Params))
	{
		for (const FOverlapResult& Result : Results)
		{
			ASwarmingRangedAgent* Other = Cast<ASwarmingRangedAgent>(Result.GetActor());
			if (Other && Other != this)
			{
				FVector ToOther = GetActorLocation() - Other->GetActorLocation();
				float Distance = ToOther.Size();

				if (Distance > 0)
				{
					Separation += ToOther.GetSafeNormal() / Distance;
					Cohesion += Other->GetActorLocation();
					Alignment += Other->GetVelocity().GetSafeNormal();
					NeighborCount++;
				}
			}
		}
	}

	FVector Offset = FVector::ZeroVector;
	if (NeighborCount > 0)
	{
		Cohesion = ((Cohesion / NeighborCount) - GetActorLocation()).GetSafeNormal();
		Separation = Separation.GetSafeNormal();
		Alignment = (Alignment / NeighborCount).GetSafeNormal();

		Offset = (Cohesion * CohesionWeight) +
			(Separation * SeparationWeight) +
			(Alignment * AlignmentWeight) +
			(WanderOffset * .1);
	}
	else {
		Offset += WanderOffset;
	}

	return Offset.GetSafeNormal();
}

void ASwarmingRangedAgent::UpdatedWanderOffset()
{
	WanderOffset = FMath::VRand().GetSafeNormal() * 10.f;
}

