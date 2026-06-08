// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/BirdCompanion.h"
#include "Engine/DamageEvents.h"
#include "Components/CapsuleComponent.h"
#include "AI/BirdCompanionAIController.h"
#include "Actors/BasePlayer.h"


// Sets default values
ABirdCompanion::ABirdCompanion()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	DashEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Dash")); 
	DashEffect->SetupAttachment(GetMesh());
	DashEffect->bAutoActivate = false; 
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned; 
	AIControllerClass = ABirdCompanionAIController::StaticClass(); 
}

// Called when the game starts or when spawned
void ABirdCompanion::BeginPlay()
{
	Super::BeginPlay();
	APawn* OwnerPawn = Cast<APawn>(GetOwner()); 
	if (OwnerPawn) 
	{
		OwnerController = OwnerPawn->GetController(); 
	}
	GetCapsuleComponent()->OnComponentBeginOverlap.AddDynamic(this, &ABirdCompanion::HandleOverLap); 
}

// Called every frame
void ABirdCompanion::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ABirdCompanion::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ABirdCompanion::HandleOverLap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	FDamageEvent damageEvent; 
	float DamageApplied = OtherActor->TakeDamage(Damage, damageEvent, OwnerController, this); 
}

