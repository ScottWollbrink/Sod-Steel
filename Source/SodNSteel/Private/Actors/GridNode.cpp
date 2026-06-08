// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/GridNode.h"
#include "Actors/GridMap.h"

// Sets default values
AGridNode::AGridNode()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;

}

void AGridNode::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (Mesh)
	{
		Mesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly); 
		Mesh->SetCollisionObjectType(ECC_WorldStatic); 
		Mesh->SetCollisionResponseToAllChannels(ECR_Ignore); 
		Mesh->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block); 
		Mesh->SetVisibility(true); 
	}

	if (AGridMap* Mapgrid = Cast<AGridMap>(GetOwner())) 
	{
		IsBombastic = Mapgrid->GetBomb(); 
	}
}

bool AGridNode::GetboolBomb()
{
	return IsBombastic;
}

void AGridNode::SetIndex(int spawnX, int spawnY)
{
	X = spawnX;
	Y = spawnY;
}

int AGridNode::GetIndexX()
{
	return X;
}

int AGridNode::GetIndexY()
{
	return Y;
}

// Called when the game starts or when spawned
void AGridNode::BeginPlay()
{
	Super::BeginPlay();
	if (DefaultMesh)
	{
		Mesh->SetStaticMesh(DefaultMesh);
		UE_LOG(LogTemp, Warning, TEXT("Mesh is set: %s"), *Mesh->GetStaticMesh()->GetName()); 
	}

}

// Called every frame
void AGridNode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (bIsGrowing)
	{
		FVector CurrentLocation = SpawnedGrass->GetActorLocation();
		FVector NewLocation = FMath::VInterpConstantTo(CurrentLocation, TargetLocation, DeltaTime, GrowSpeed);

		SpawnedGrass->SetActorLocation(NewLocation);

		if (FVector::Dist(NewLocation, TargetLocation) < 1.f)
		{
			SpawnedGrass->SetActorLocation(TargetLocation);
			bIsGrowing = false;
		}
	}
}

void AGridNode::SetGrassActive(bool Active)
{
	if (!Mesh) return;

	UMaterialInterface* MaterialToApply = nullptr;

	if (Active)
	{
		FVector SpawnLocation = GetActorLocation() + FVector(0.f, 0.f, Mesh->Bounds.BoxExtent.Z - GrassUndergroundUnits);
		FRotator SpawnRotation = FRotator::ZeroRotator;
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		TargetLocation = GetActorLocation() + FVector(0.f, 0.f, Mesh->Bounds.BoxExtent.Z);
		SpawnedGrass = GetWorld()->SpawnActor<AGrassActor>(GrassActor, SpawnLocation, SpawnRotation, SpawnParams);
		if (SpawnedGrass)
		{
			SpawnedGrass->SetOwner(this);
		}
		bIsGrowing = true;
	}
	else
	{

		if (SpawnedGrass)
		{
			SpawnedGrass->Destroy();
			SpawnedGrass = nullptr;
		}
	}
}

bool AGridNode::HasActiveGrass() const
{
	return SpawnedGrass != nullptr && !SpawnedGrass->IsPendingKill();
}

void AGridNode::OnGrassDestroyed()
{
	SpawnedGrass = nullptr;

	AGridMap* ParentGrid = Cast<AGridMap>(GetOwner());
	if (ParentGrid)
	{
		ParentGrid->OnGrassNodeDestroyed(this);
	}
}

