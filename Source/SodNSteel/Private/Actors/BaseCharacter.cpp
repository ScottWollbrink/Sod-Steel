// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/BaseCharacter.h"
//#include "Actors/HealthComponent.h" removed for stats component
#include "Actors/StatComponent.h"
#include "Actors/BaseWeapon.h"
#include "Actors/BaseRangedWeapon.h"
#include "Actors/PlayerAnimInstance.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "Actors/BasePlayer.h"

// Sets default values
ABaseCharacter::ABaseCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;


	GetMesh()->SetRelativeRotation(FRotator(0., -112.5, 0.));
	GetMesh()->SetRelativeLocation(FVector(0., 0., -90.0));

	WeaponChildActor = CreateDefaultSubobject<UChildActorComponent>("WeaponActor");
	WeaponChildActor->SetupAttachment(GetMesh(), "PlaceWeaponHere");
	
	FireParticleComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("FireParticle"));
	FireParticleComponent->SetupAttachment(RootComponent);
	FireParticleComponent->SetAutoActivate(false);
	
	SlowParticleComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("SlowParticle"));
	SlowParticleComponent->SetupAttachment(RootComponent);
	SlowParticleComponent->SetAutoActivate(false);

	StatComponent = CreateDefaultSubobject<UStatComponent>("StatComponent");

}

// Called when the game starts or when spawned
void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	WeaponChildActor->SetChildActorClass(WeaponClass);
	// must set owner of child actor for checking if enemies are hitting each other
	WeaponChildActor->GetChildActor()->SetOwner(this);
	Weapon = Cast<ABaseWeapon>(WeaponChildActor->GetChildActor());
	if (!Weapon) {
		Destroy();
	}
	AnimationInstance = Cast<UPlayerAnimInstance>(GetMesh()->GetAnimInstance());
	if (!AnimationInstance) {
		Destroy();
	}
	
	Weapon->OnAttack.AddDynamic(this, &ABaseCharacter::CallAttackAnimation);
	AnimationInstance->OnSwingFollowThroughEnded.AddDynamic(Weapon, &ABaseWeapon::InitalSwingStopped);
	ABaseRangedWeapon* RangedWeapon = Cast<ABaseRangedWeapon>(Weapon);
	if (RangedWeapon) {
		AnimationInstance->OnFireRangedAttack.AddDynamic(RangedWeapon, &ABaseRangedWeapon::FireRangedAttack);
	}
	StatComponent->OnDeath.AddDynamic(this, &ABaseCharacter::HandleDeathStart);


	if (FireParticleSystem) {
		FireParticleComponent->SetAsset(FireParticleSystem);
		FireParticleComponent->SetNiagaraVariableObject(TEXT("User.SkeletalMesh"), GetMesh());
	}
	
	if (SlowParticleSystem) {
		SlowParticleComponent->SetAsset(SlowParticleSystem);
		SlowParticleComponent->SetNiagaraVariableObject(TEXT("User.SkeletalMesh"), GetMesh());
	}
	
}

void ABaseCharacter::HandleDeathStart(float NewValue, float MaxValue)
{
	AnimationInstance->DeathAnimation();
	this->SetActorEnableCollision(false);
	Weapon->OwnerDied();
	if (bIsEnemy)
	{
		if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
		{
			if (ABasePlayer* P = Cast<ABasePlayer>(PC->GetPawn()))
			{
				if (UStatComponent* SC = P->GetStatComponent())
				{
					SC->AddKills(1);
				}
			}
		}
	}
}

UStatComponent* ABaseCharacter::GetStatComponent() const
{
	return StatComponent;
}

bool ABaseCharacter::getIsEnemy() const
{
	return bIsEnemy; 
}

void ABaseCharacter::CallAttackAnimation()
{
	AnimationInstance->AttackAnimation();
}

void ABaseCharacter::TurnOnFireParticle()
{
	if (FireParticleSystem) {
		FireParticleComponent->Activate(true);
	}
}

void ABaseCharacter::TurnOffFireParticle()
{
	if (FireParticleSystem) {
		FireParticleComponent->Deactivate();
	}
}

void ABaseCharacter::TurnOnSlowParticle()
{
	if (SlowParticleSystem) {
		SlowParticleComponent->Activate(true);
	}
}

void ABaseCharacter::TurnOffSlowParticle()
{
	if (SlowParticleSystem) {
		SlowParticleComponent->Deactivate();
	}
}

