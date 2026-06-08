// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/GridMap.h"
#include "TimerManager.h"

// Sets default values
AGridMap::AGridMap()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

void AGridMap::SpawnGrid()
{
	for (AGridNode* Node : GridArray)
	{
		Node->Destroy();
	}
	GridArray.Empty();
	FVector Origin = GetActorLocation();
	for (int i = 0; i < GridWidth; i++)
	{
		for (int j = 0; j < GridHeight; j++)
		{
			FVector SpawnLocation = Origin + FVector(i * TileSize, j * TileSize, FloorHeight);
			FRotator SpawnRotation = FRotator(0, 0, 0);
			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = this;
			AGridNode* NewNode = GetWorld()->SpawnActor<AGridNode>(NodeClass, SpawnLocation, SpawnRotation, SpawnParams);
			NewNode->SetIndex(i, j);
			GridArray.Add(NewNode);
		}
	}
}

void AGridMap::SpawnGrassDelay()
{
	if (!RandomGrassSpawn)
	{
		if (NodeQueue.Num() == 0)
		{
			GetWorld()->GetTimerManager().ClearTimer(GrassTimerHandle);
			return;
		}

		AGridNode* Current = NodeQueue[0];
		NodeQueue.RemoveAt(0);

		if (Current != nullptr)
		{
			Current->SetGrassActive(true);
			ActiveGrassCount++;


			if (ActiveGrassCount == GridArray.Num() && !bHasUnlockedGrowAchievement)
			{
				bHasUnlockedGrowAchievement = true;
				UAchievementSubsystem* AchievementSubsystem = UGameplayStatics::GetGameInstance(GetWorld())->GetSubsystem<UAchievementSubsystem>();
				if (AchievementSubsystem)
				{
					AchievementSubsystem->UnlockAchievement("ACHIEVEMENT_MORE_YOU_GROW");
				}
			}


			if (Current->IsGoal)
			{
				GetWorld()->GetTimerManager().ClearTimer(GrassTimerHandle);
				UE_LOG(LogTemp, Warning, TEXT("Goal was reached"));
				return;
			}

			TArray<AGridNode*> Neighbors = GetNeighbors(Current);

			for (AGridNode* Neighbor : Neighbors)
			{
				if (!VisitedNodes.Contains(Neighbor))
				{
					VisitedNodes.Add(Neighbor);
					NodeQueue.Add(Neighbor);
				}
			}
		}
	}
	else
	{
		if (NodeQueue.Num() == 0)
		{
			GetWorld()->GetTimerManager().ClearTimer(GrassTimerHandle);
			return;
		}

		int RandomIndex = FMath::RandRange(0, NodeQueue.Num() - 1);
		AGridNode* Current = NodeQueue[RandomIndex];
		NodeQueue.RemoveAt(RandomIndex);

		if (Current)
		{
			Current->SetGrassActive(true);
			ActiveGrassCount++;


			if (ActiveGrassCount == GridArray.Num() && !bHasUnlockedGrowAchievement)
			{
				bHasUnlockedGrowAchievement = true;
				UAchievementSubsystem* AchievementSubsystem = UGameplayStatics::GetGameInstance(GetWorld())->GetSubsystem<UAchievementSubsystem>();
				if (AchievementSubsystem)
				{
					AchievementSubsystem->UnlockAchievement("ACHIEVEMENT_MORE_YOU_GROW");
				}
			}
		}
	}
}

void AGridMap::SpawnPlayerTriggeredGrassDelay()
{
	int QueueSize = NodeQueue.Num();
	if (QueueSize == 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(GrassTimerHandle);
		return;
	}

	AGridNode* Current = NodeQueue[0];
	NodeQueue.RemoveAt(0);

	Current->SetGrassActive(true);
	ActiveGrassCount++;
	VisitedNodes.Add(Current);

	TArray<AGridNode*> Neighbors = GetNeighbors(Current);
	for (AGridNode* Neighbor : Neighbors)
	{
		if (!VisitedNodes.Contains(Neighbor))
		{
			VisitedNodes.Add(Neighbor);
			NodeQueue.Add(Neighbor);
		}
	}

	if (ActiveGrassCount == GridArray.Num() && !bHasUnlockedGrowAchievement)
	{
		bHasUnlockedGrowAchievement = true;
		UGameplayStatics::GetGameInstance(GetWorld())->GetSubsystem<UAchievementSubsystem>()->UnlockAchievement("ACHIEVEMENT_MORE_YOU_GROW");
	}
}

void AGridMap::OnGrassNodeDestroyed(AGridNode* Node)
{
	if (!Node) return;

	ActiveGrassCount--;
	DestroyedGrassCount++;


	if (DestroyedGrassCount == GridArray.Num())
	{
		UAchievementSubsystem* AchievementSubsystem = UGameplayStatics::GetGameInstance(GetWorld())->GetSubsystem<UAchievementSubsystem>();
		if (AchievementSubsystem)
		{
			AchievementSubsystem->UnlockAchievement("ACHIEVEMENT_REAP_WHAT_YOU_SOW");
		}
	}
}

void AGridMap::CheckAllGrassStatus()
{
	int32 activeCount = 0;

	for (AGridNode* Node : GridArray)
	{
		if (Node && Node->HasActiveGrass())
		{
			activeCount++;
		}
	}


	ActiveGrassCount = activeCount;
}

void AGridMap::EndLevel()
{

	// Check if all grass is active for the "Grass Master" achievement
	CheckAllGrassStatus();

	if (ActiveGrassCount == GridArray.Num())
	{
		UAchievementSubsystem* AchievementSubsystem = UGameplayStatics::GetGameInstance(GetWorld())->GetSubsystem<UAchievementSubsystem>();
		if (AchievementSubsystem)
		{
			AchievementSubsystem->UnlockAchievement("ACHIEVEMENT_ALL_GRASS_ACTIVE");
		}
	}
}


AGridNode* AGridMap::GetNodeAt(int X, int Y) const
{
	if (X < 0 || X >= GridWidth || Y < 0 || Y >= GridHeight)
	{
		return nullptr;
	}


	int Index = X * GridHeight + Y;

	if (GridArray.IsValidIndex(Index))
	{
		return GridArray[Index];
	}
	else
	{
		return nullptr;
	}

}

bool AGridMap::GetBomb()
{
	return IsBomb;
}

void AGridMap::SpawnGrassBF()
{
	if (IsBomb)
	{
		for (AGridNode* Node : GridArray)
		{
			if (Node)
			{
				Node->SetGrassActive(true);
				ActiveGrassCount++;
			}
		}
		return;
	}
	if (bPlayerTriggeredSpread)
	{
		AGridNode* StartNode = GetNodeAt(PlayerTriggeredNodeIndexX, PlayerTriggeredNodeIndexY);
		UE_LOG(LogTemp, Warning, TEXT("Player triggered mapgrid at (%d, %d)"), PlayerTriggeredNodeIndexX, PlayerTriggeredNodeIndexY);

		VisitedNodes.Empty();
		NodeQueue.Empty();

		VisitedNodes.Add(StartNode);
		NodeQueue.Add(StartNode);

		bPlayerTriggeredSpread = false;

		GetWorld()->GetTimerManager().SetTimer(GrassTimerHandle, this, &AGridMap::SpawnPlayerTriggeredGrassDelay, GrassDelay, true);
	}
	else if (!RandomGrassSpawn)
	{
		AGridNode* StartNode = nullptr;
		AGridNode* GoalNode = nullptr;

		int starcount = 0;
		int goalcount = 0;

		for (AGridNode* Node : GridArray)
		{
			if (Node->IsStart)
			{
				StartNode = Node;
				starcount++;
			}
			if (Node->IsGoal)
			{
				GoalNode = Node;
				goalcount++;
			}
		}

		if (!StartNode || !GoalNode)
		{
			UE_LOG(LogTemp, Warning, TEXT("Missing Start or Goal Gridnode"));
			return;
		}
		if (starcount != 1 || goalcount != 1)
		{
			UE_LOG(LogTemp, Warning, TEXT("Too Many Start or Goal Gridnodes"));
			return;
		}

		VisitedNodes.Empty();
		NodeQueue.Empty();

		VisitedNodes.Add(StartNode);
		NodeQueue.Add(StartNode);


		// Had to do this in order for the delay to work properly
		GetWorld()->GetTimerManager().SetTimer(GrassTimerHandle, this, &AGridMap::SpawnGrassDelay, GrassDelay, true);
	}
	else
	{
		NodeQueue = GridArray;
		GetWorld()->GetTimerManager().SetTimer(GrassTimerHandle, this, &AGridMap::SpawnGrassDelay, GrassDelay, true);
	}
}

TArray<AGridNode*> AGridMap::GetNeighbors(AGridNode* Node)
{
	TArray<AGridNode*> Neighbors;

	int X = Node->X;
	int Y = Node->Y;

	/*std::vector<std::pair<int, int>> offset;

	offset = { 1,  0}, {-1,  0},{ 0,  1},{ 0, -1},{ 1,  1},{-1,  1},{ 1, -1},{-1, -1};*/
	const TArray<FIntPoint> OffSets =
	{
		{ 1,  0}, {-1,  0},{ 0,  1},{ 0, -1},{ 1,  1},{-1,  1},{ 1, -1},{-1, -1}
	};

	for (const FIntPoint& Off : OffSets)
	{
		int NX = X + Off.X;
		int NY = Y + Off.Y;

		if (NX >= 0 && NX < GridWidth && NY >= 0 && NY < GridHeight)
		{
			AGridNode* Neighbor = GetNodeAt(NX, NY);
			if (Neighbor)
			{
				Neighbors.Add(Neighbor);
			}
		}
	}

	return Neighbors;
}



// Called when the game starts or when spawned
void AGridMap::BeginPlay()
{
	Super::BeginPlay();
	ActiveGrassCount = 0;
	DestroyedGrassCount = 0;
}

void AGridMap::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
}

// Called every frame
void AGridMap::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

