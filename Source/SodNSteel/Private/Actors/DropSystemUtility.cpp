// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/DropSystemUtility.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
ADropSystemUtility::ADropSystemUtility()
{
    // Set this actor to call Tick() every frame. You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ADropSystemUtility::BeginPlay()
{
    Super::BeginPlay();
}

// Called every frame
void ADropSystemUtility::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void ADropSystemUtility::SpawnDrop(TSubclassOf<AActor> ItemToSpawn, float ChanceToDrop, FVector Location, float DropRadius)
{
    UWorld* World = GEngine->GetWorldFromContextObject(GEngine->GameViewport->GetWorld(), EGetWorldErrorMode::LogAndReturnNull);
    if (!World || !ItemToSpawn)
    {
        return;
    }

   
    float RandomValue = FMath::FRand();
    if (RandomValue <= ChanceToDrop)
    {
      
        FVector RandomOffset = UKismetMathLibrary::RandomUnitVector() * FMath::FRand() * DropRadius;
        RandomOffset.Z = 0; 
        FVector SpawnLocation = Location + RandomOffset;
        SpawnLocation.Z += 50.0f; 

      
        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
        World->SpawnActor<AActor>(ItemToSpawn, SpawnLocation, FRotator::ZeroRotator, SpawnParams);
    }
}

