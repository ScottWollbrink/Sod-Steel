// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/ItemSpawnManager.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"

AItemSpawnManager::AItemSpawnManager()
{
	PrimaryActorTick.bCanEverTick = true;

	SpawnBounds = FVector(1000.0f, 1000.0f, 0.0f);
}

void AItemSpawnManager::BeginPlay()
{
	Super::BeginPlay();

	if (ItemsToSpawn.Num() > 0)
	{
		if (bSpawnOnce)
		{
		 
			for (int32 i = 0; i < MaxItems; i++)
			{
				SpawnItem();
			}
		}
		else
		{
			
			GetWorldTimerManager().SetTimer(SpawnTimerHandle, this, &AItemSpawnManager::SpawnItem, SpawnInterval, true);
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("ItemSpawnManager: No items to spawn. Add items to the ItemsToSpawn array."));
	}
}

void AItemSpawnManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AItemSpawnManager::SpawnItem()
{
	if (CurrentItemCount >= MaxItems || ItemsToSpawn.Num() == 0)
		return;

	FVector SpawnLocation = GetRandomSpawnLocation();
	int32 RandomIndex = FMath::RandRange(0, ItemsToSpawn.Num() - 1);
	TSubclassOf<AActor> ItemToSpawn = ItemsToSpawn[RandomIndex];
	if (ItemToSpawn)
	{

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		AActor* SpawnedItem = GetWorld()->SpawnActor<AActor>(ItemToSpawn, SpawnLocation, FRotator::ZeroRotator, SpawnParams);
		if (SpawnedItem)
		{

			CurrentItemCount++;

			SpawnedItem->OnDestroyed.AddDynamic(this, &AItemSpawnManager::OnItemDestroyed);
			UE_LOG(LogTemp, Verbose, TEXT("ItemSpawnManager: Spawned item at location: %s"), *SpawnLocation.ToString());
		}
	}
}

FVector AItemSpawnManager::GetRandomSpawnLocation()
{
	float RandomX = FMath::RandRange(-SpawnBounds.X, SpawnBounds.X);
	float RandomY = FMath::RandRange(-SpawnBounds.Y, SpawnBounds.Y);

	FVector Origin = GetActorLocation();

	FVector RandomPoint = Origin + FVector(RandomX, RandomY, SpawnHeight);

	FHitResult HitResult;
	FVector TraceStart = RandomPoint;
	FVector TraceEnd = RandomPoint - FVector(0, 0, 1000);
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	GetWorld()->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, ECC_Visibility, QueryParams);
	if (HitResult.bBlockingHit)
	{
		return HitResult.Location + FVector(0, 0, 20);
	}

	return RandomPoint;
}

void AItemSpawnManager::OnItemDestroyed(AActor* DestroyedActor)
{
	CurrentItemCount = FMath::Max(0, CurrentItemCount - 1);

	
	if (!bSpawnOnce && CurrentItemCount < MaxItems)
	{
	
	}
}


