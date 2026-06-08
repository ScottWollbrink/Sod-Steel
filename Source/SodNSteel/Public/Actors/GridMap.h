// Fill out your copyright notice in the Description page of Project Settings.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GridNode.h"
#include "AchievementSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "GridMap.generated.h"

UCLASS()
class SODNSTEEL_API AGridMap : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGridMap();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	int GridWidth;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	int GridHeight;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	float TileSize;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	float FloorHeight;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	float GrassDelay;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	TSubclassOf<class AGridNode> NodeClass;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
	bool RandomGrassSpawn;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bury")
	bool IsBomb = false;

	UFUNCTION(CallInEditor, Category = "Grid")
	void SpawnGrid();

	UFUNCTION(CallInEditor, Category = "Grid")
	void SpawnGrassDelay();

	UFUNCTION(CallInEditor, Category = "Grid")
	void SpawnPlayerTriggeredGrassDelay();

	UFUNCTION(BlueprintCallable, Category = "Grid")
	AGridNode* GetNodeAt(int X, int Y) const;

	UFUNCTION(BlueprintCallable, Category = "Grid")
	bool GetBomb();

	UFUNCTION(CallInEditor, Category = "Grid")
	void SpawnGrassBF();

	UFUNCTION(BlueprintCallable, Category = "Grid")
	TArray<AGridNode*> GetNeighbors(AGridNode* Node);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid")
	TArray<AGridNode*> GridArray;

	UPROPERTY()
	TSet<AGridNode*> VisitedNodes; 

	UPROPERTY() 
	TArray<AGridNode*> NodeQueue;

	UPROPERTY() 
	bool bPlayerTriggeredSpread = false; 

	UPROPERTY() 
	int PlayerTriggeredNodeIndexX;

	UPROPERTY() 
	int PlayerTriggeredNodeIndexY;

	void OnGrassNodeDestroyed(AGridNode* Node);
	void CheckAllGrassStatus();
	void EndLevel();



protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void OnConstruction(const FTransform& Transform) override;

private:
	FTimerHandle GrassTimerHandle; 

	int32 ActiveGrassCount = 0;
	int32 DestroyedGrassCount = 0;
	bool bHasUnlockedGrowAchievement = false;



public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
