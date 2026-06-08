// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Actors/BasePlayer.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/BoxComponent.h"
#include "AchievementSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "GrassActor.generated.h"



UCLASS()
class SODNSTEEL_API AGrassActor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AGrassActor();
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Heal")
	float HealingAmount;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Bury")
	bool bIsBomb = false;
	UPROPERTY(VisibleAnywhere, Category = "Collision") 
	UBoxComponent* GrassCollision;  
	bool bIsBuried = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid") 
	float GrassUndergroundUnits = 120.0f;  
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grass Growth")
	float BurySpeed = 20.f;
	void ResetTouchTracking(); 
	bool HasBeenTouchedThisRound() const
	{ return bHasBeenTouchedByPlayerThisRound; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VFX")
	UNiagaraSystem* GrassExplosionEffect;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Heal")
	float HealCoolDownTime;
	bool bHasBeenTouchedByPlayer = false;
	bool bHasBeenTouchedByPlayerThisRound = false;
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;


private:
	
	UFUNCTION()
	virtual void HandleOverLap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void HandleEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	void Heal(ABasePlayer* Player);
	void ResetHealing(ABasePlayer* Player);
	FTimerHandle HealHandle;
	void OnGrassDestroyed();
};
