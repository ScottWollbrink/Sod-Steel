// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DropSystemUtility.generated.h"

UCLASS()
class SODNSTEEL_API ADropSystemUtility : public AActor
{

    GENERATED_BODY()

public:

    ADropSystemUtility();

    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drop System")
    TSubclassOf<AActor> ItemClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drop System", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float DropChance = 0.5f;

    
    UFUNCTION(BlueprintCallable, Category = "Drop System")
    static void SpawnDrop(TSubclassOf<AActor> ItemToSpawn, float ChanceToDrop, FVector Location, float DropRadius = 100.0f);

protected:
   
    virtual void BeginPlay() override;

public:
    
    virtual void Tick(float DeltaTime) override;
};