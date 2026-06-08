// Fill out your copyright notice in the Description page of Project Settings.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemSpawnManager.generated.h"
UCLASS()class SODNSTEEL_API AItemSpawnManager : public AActor





{GENERATED_BODY()
	
public:		
	
	AItemSpawnManager();
	 
protected:
	
	virtual void BeginPlay() override;

	
	UPROPERTY(EditAnywhere, Category = "Spawning")
		TArray<TSubclassOf<AActor>> ItemsToSpawn;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	FVector SpawnBounds;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float SpawnHeight = 100.0f;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	int32 MaxItems = 10;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float SpawnInterval = 5.0f;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	bool bSpawnOnce = false;

	UPROPERTY(VisibleAnywhere, Category = "Spawning")
	int32 CurrentItemCount = 0;

	FTimerHandle SpawnTimerHandle;

	UFUNCTION()
	void SpawnItem();

	FVector GetRandomSpawnLocation();

	UFUNCTION()
	void OnItemDestroyed(AActor* DestroyedActor);

public:	
	
	virtual void Tick(float DeltaTime) override;
};