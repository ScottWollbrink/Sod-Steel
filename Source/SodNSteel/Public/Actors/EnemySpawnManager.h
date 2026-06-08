// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemySpawnManager.generated.h"

class AEnemySpawnPoint;
class ABaseCharacter;
class ASNSGameMode;
class UCurveFloat;         

UCLASS()
class SODNSTEEL_API AEnemySpawnManager : public AActor
{
	GENERATED_BODY()

public:
	AEnemySpawnManager();

	UFUNCTION(BlueprintCallable)
	void DisableSpawning();                                          // single declaration
	FORCEINLINE TSubclassOf<ABaseCharacter> GetBossClass() const { return BossClass; }

protected:
	virtual void BeginPlay() override;

	// ---------- TUNABLES ---------- 
	UPROPERTY(EditAnywhere, Category = "Spawning|Enemy Pools")
	TArray<TSubclassOf<ABaseCharacter>> WeakEnemies;

	UPROPERTY(EditAnywhere, Category = "Spawning|Enemy Pools")
	TArray<TSubclassOf<ABaseCharacter>> MediumEnemies;

	UPROPERTY(EditAnywhere, Category = "Spawning|Enemy Pools")
	TArray<TSubclassOf<ABaseCharacter>> StrongEnemies;

	UPROPERTY(EditAnywhere, Category = "Spawning|Enemy Pools")
	TSubclassOf<ABaseCharacter> BossClass;

	UPROPERTY(EditAnywhere, Category = "Spawning|Herds")
	float HerdChance = 0.05f;

	UPROPERTY(EditAnywhere, Category = "Spawning|Herds")
	FIntPoint HerdSizeRange = { 1, 3 };

	// ---------- TIMING ---------- 
	UPROPERTY(EditAnywhere, Category = "Spawning|Timing", meta = (ClampMin = "0.1"))
	float InitialSpawnInterval = 5.0f;

	UPROPERTY(EditAnywhere, Category = "Spawning|Timing",meta = (ClampMin = "0.1"))
	float MinSpawnInterval = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Spawning|Timing",
		meta = (ClampMin = "1"))
	int32 MaxConcurrentEnemies = 25;
	

	// ---------- OPTIONAL DIFFICULTY CURVE ---------- ( I currently do not have a fool proof way of testign this... i have some ideas but they are not implemented yet , will also do error cehcking )
	UPROPERTY(EditAnywhere, Category = "Spawning|Scaling")
	UCurveFloat* DifficultyCurve;

	UPROPERTY() class UCountdownTimer* CountdownTimer = nullptr;
	float       InitialHUDTime = 1.f;

	//-------Runtime
	UPROPERTY()
	TArray<AEnemySpawnPoint*> SpawnPoints;



private:
	FTimerHandle SpawnTimer;
	FTimerHandle StartTimer;  
	ASNSGameMode* GameMode = nullptr;

	void SpawnEnemy();
	TSubclassOf<ABaseCharacter> PickEnemyClass(float NormalisedTime) const;
	void ApplyScaling(ABaseCharacter* Enemy, float NormalisedTime) const;
	void CountdownStart();
};

