// Fill out your copyright notice in the Description page of Project Settings.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GrassActor.h"
#include "Components/StaticMeshComponent.h"
#include "AchievementSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "GridNode.generated.h"

UCLASS()
class SODNSTEEL_API AGridNode : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGridNode();

	virtual void OnConstruction(const FTransform& Transform) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	bool IsGoal;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	bool IsBombastic = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	bool IsStart;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	float GrassUndergroundUnits = 60.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	UStaticMesh* DefaultMesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	UStaticMesh* GrassMesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	UMaterialInterface* DefaultMaterial;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	UMaterialInterface* GrassMaterial;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	TSubclassOf<class AGrassActor> GrassActor;
	UPROPERTY()
	AGrassActor* SpawnedGrass;

	UFUNCTION(BlueprintCallable, Category = "Grid")
	bool GetboolBomb();


	UPROPERTY(BlueprintReadOnly, Category = "Grid")
	int X;

	UPROPERTY(BlueprintReadOnly, Category = "Grid")
	int Y;

	UFUNCTION(BlueprintCallable, Category = "Grid")
	void SetIndex(int spawnX, int spawnY);

	UFUNCTION(BlueprintCallable, Category = "Grid")
	int GetIndexX();

	UFUNCTION(BlueprintCallable, Category = "Grid")
	int GetIndexY();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grass Growth")
	float GrowSpeed = 20.f; 

	FVector TargetLocation;
	bool bIsGrowing = false;

	void OnGrassDestroyed();
	bool HasActiveGrass() const;


protected:

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	UStaticMeshComponent* Mesh;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	void SetGrassActive(bool Active);
};
