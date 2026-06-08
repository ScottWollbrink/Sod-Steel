// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actors/BaseRangedAgent.h"
#include "SwarmingRangedAgent.generated.h"


class UNiagaraSystem;
class UNiagaraComponent;
/**
 * 
 */
UCLASS()
class SODNSTEEL_API ASwarmingRangedAgent : public ABaseRangedAgent
{
	GENERATED_BODY()

public:
	ASwarmingRangedAgent();

protected:
	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;
	virtual void Destroyed() override;

	void FireBeam(const FVector& BeamStart, const FVector& BeamEnd);
	void StopBeam();
	void ApplyDOT();
	bool CanSeePlayer(const FVector& EnemyLoc, const FVector& PlayerLoc, FVector& OutHitLocation);


	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Variables|Swarm|Update");
	float UpdateInterval = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flocking")
	float FlockingRadius = 500.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flocking")
	float SeparationWeight = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flocking")
	float CohesionWeight = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flocking")
	float AlignmentWeight = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flocking")
	float PlayerChaseWeight = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flocking")
	float PlayerDetectionRadius = 200.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flocking")
	float MoveDistance = 300.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flocking")
	float TurnSpeed = 3.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	float DamageOverTime = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	float DamageOverTimeRate = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	float AttackRange = 1000.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	UNiagaraSystem* AttackFX;

	UPROPERTY()
	UNiagaraComponent* AttackFXComponent;

private:
	void UpdateSwarmDestination();
	FVector CalculateOffset();
	void UpdatedWanderOffset();


	AActor* PlayerActor;
	FTimerHandle MoveTimer;

	FTimerHandle WanderTimer;
	FVector WanderOffset = FVector::ZeroVector;

	UPROPERTY(VisibleAnywhere)
	FVector CurrentDirection;

	FTimerHandle DamageTimerHandle;
	bool bIsBeamActive = false;

	FVector CurrentBeamEnd;
	
};
