// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/GrassActor.h"
#include "Components/StaticMeshComponent.h"
#include "Actors/StatComponent.h"
#include "Actors/BaseRangedAgent.h"
#include "Actors/BaseMeleeAgent.h"
#include "Actors/GridNode.h"
#include "Engine/DamageEvents.h"

// Sets default values
AGrassActor::AGrassActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	GrassCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("GrassCollision"));
	RootComponent = GrassCollision;

	GrassCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	GrassCollision->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);
	GrassCollision->SetGenerateOverlapEvents(true);

	GrassCollision->InitBoxExtent(FVector(102.4f, 102.4f, 40.0f));
	GrassCollision->SetRelativeLocation(FVector(0.f, 0.f, 15.f));

	AGridNode* OwnerNode = Cast<AGridNode>(GetOwner());
	if (!OwnerNode)
	{
		return;
	}

	bIsBomb = OwnerNode->GetboolBomb();


}

// Called when the game starts or when spawned
void AGrassActor::BeginPlay()
{
	Super::BeginPlay();
	if (GrassCollision)
	{
		GrassCollision->OnComponentBeginOverlap.AddDynamic(this, &AGrassActor::HandleOverLap);
		GrassCollision->OnComponentEndOverlap.AddDynamic(this, &AGrassActor::HandleEndOverlap);

	}
	if (GrassExplosionEffect)
	{
		FVector spawnlocation = GetActorLocation() + FVector(0.f, 0.f, 70.f);
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(),GrassExplosionEffect,spawnlocation,GetActorRotation());
	}
}

// Called every frame
void AGrassActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!bIsBomb)
	{
		if (bIsBuried)
		{
			FVector CurrentLocation = this->GetActorLocation();
			FVector TargetLocation = GetActorLocation() + FVector(0.f, 0.f, CurrentLocation.Z - GrassUndergroundUnits);
			FVector NewLocation = FMath::VInterpConstantTo(CurrentLocation, TargetLocation, DeltaTime, BurySpeed);
			this->SetActorLocation(NewLocation);
			if (FVector::Dist(NewLocation, TargetLocation) < 1.f)
			{
				this->SetActorLocation(TargetLocation);
				bIsBuried = false;

				// Notify the grid map that this grass is destroyed
				OnGrassDestroyed();

				// Get the owner grid node
				AGridNode* OwnerNode = Cast<AGridNode>(GetOwner());
				if (OwnerNode)
				{
					OwnerNode->OnGrassDestroyed();
				}
			}
		}
	}

}
void AGrassActor::HandleOverLap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor) return;

	ABasePlayer* Player = Cast<ABasePlayer>(OtherActor);
	ABaseRangedAgent* RangedAgent = Cast<ABaseRangedAgent>(OtherActor);
	ABaseMeleeAgent* MeleeAgent = Cast<ABaseMeleeAgent>(OtherActor);

	if (Player)
	{
		// Check for "Touch Grass" achievement if this is the first time
		if (!bHasBeenTouchedByPlayer)
		{
			bHasBeenTouchedByPlayer = true;
			UAchievementSubsystem* AchievementSubsystem = UGameplayStatics::GetGameInstance(GetWorld())->GetSubsystem<UAchievementSubsystem>();
			if (AchievementSubsystem)
			{
				AchievementSubsystem->UnlockAchievement("ACHIEVEMENT_TOUCH_GRASS");
			}
		}

		bHasBeenTouchedByPlayerThisRound = true;

		if (!Player->IsHealing())
		{
			Heal(Player);
		}
	}
	if (!bIsBomb)
	{
		if (RangedAgent || MeleeAgent)
		{
			bIsBuried = true;
		}
	}



}
void AGrassActor::ResetTouchTracking()
{
	bHasBeenTouchedByPlayerThisRound = false;
}

void AGrassActor::OnGrassDestroyed()
{
	// This will be called when the grass is considered destroyed 
	// The GridMap will use this to track destroyed grass
}


void AGrassActor::HandleEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!OtherActor) return;

	if (Cast<ABaseRangedAgent>(OtherActor) || Cast<ABaseMeleeAgent>(OtherActor))
	{

		bIsBuried = false;
	}
}

void AGrassActor::Heal(ABasePlayer* Player)
{
	if (!Player || Player->IsHealing()) return;

	Player->SetHealing(true);

	GetWorld()->GetTimerManager().SetTimer(HealHandle, [Player]()
		{
			if (IsValid(Player))
			{
				Player->SetHealing(false);
			}
		}, HealCoolDownTime, false);


	if (UStatComponent* StatComp = Player->GetStatComponent())
	{
		const bool bHealed = StatComp->ApplyDamage(HealingAmount);
	}
}

void AGrassActor::ResetHealing(ABasePlayer* Player)
{
	Player->SetHealing(false);
}

