// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/StatComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Actors/BasePlayer.h" 
#include "GameFramework/CharacterMovementComponent.h"
#include "Actors/BaseRangedAgent.h"
#include "Actors/SNSSaveGame.h"
#include "Actors/BaseMeleeAgent.h"
#include "Actors/BaseProjectile.h"
#include "Actors/AchievementSubsystem.h"

// Sets default values for this component's properties
UStatComponent::UStatComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
}

// Called when the game starts
void UStatComponent::BeginPlay()
{
	Super::BeginPlay();

	// Initialised
	CurrentHealth = MaxHealth;
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);

	CurrentStamina = MaxStamina;
	OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina);

	// Initialize currency
	CurrentCurrency = StartingCurrency;
	OnCurrencyChanged.Broadcast(CurrentCurrency);
	LoadCurrency();

	UE_LOG(LogTemp, Warning, TEXT("StatComponent delegates called"));

	// Bind to built‑in damage interface so you don't have to call ApplyDamage manually
	if (AActor* Owner = GetOwner())
	{
		Owner->OnTakeAnyDamage.AddDynamic(this, &UStatComponent::HandleTakeAnyDamage);
	}

	// Pushes the speed into characters (We need to make sure they have the movement component)
	if (ACharacter* Char = Cast<ACharacter>(GetOwner()))
	{
		if (Char->GetCharacterMovement())
		{
			Char->GetCharacterMovement()->MaxWalkSpeed = MovementSpeed;
		}
	}
	LoadStatComp();
}

void UStatComponent::HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType*, AController*, AActor* DamageCauser)  //DamageType , InstigatedBy, DamageCauser
{
	AActor* Owner = GetOwner();
	//loop till you hit the base AActor that is not an AController
	AActor* BaseDamageCauser = DamageCauser;
	while (BaseDamageCauser && BaseDamageCauser->GetOwner() && !BaseDamageCauser->GetOwner()->IsA<AController>())
	{
		BaseDamageCauser = BaseDamageCauser->GetOwner();
	}

	// check if owner and basedamage causer are both an agent class
	if (BaseDamageCauser) {
		if ((Owner->IsA<ABaseMeleeAgent>() || Owner->IsA<ABaseRangedAgent>()) && (BaseDamageCauser->IsA<ABaseMeleeAgent>() || BaseDamageCauser->IsA<ABaseRangedAgent>())) return;
	}

	ABaseProjectile* Projectile = Cast<ABaseProjectile>(DamageCauser);
	if (Projectile) {
		if (Projectile->HasSlowEffect) {
			ApplySlow(Projectile->SlowDurration, Projectile->SlowAmmount);
		}
		else if (Projectile->HasDOT) {
			StartDot(Projectile->DOTDurration, Projectile->DOTTimePerTick, Projectile->DOTTickDamage);
		}
	}

	ApplyDamage(Damage);
}

bool UStatComponent::ApplyDamage(float RawDamage)
{
	if (const ABasePlayer* P = Cast<ABasePlayer>(GetOwner()))
	{
		if (P->bGodModeActive)        // invulnerable
		{
			return false;
		}
	}
	if (CurrentHealth <= 0.f) return false;		// already dead, F in the chat

	if (RawDamage < 0.f)        // healing
	{
		float oldHealth = CurrentHealth;
		CurrentHealth = FMath::Clamp(CurrentHealth - RawDamage, 0.f, MaxHealth);

		// Track healing for achievement if this is a player
		if (ABasePlayer* Player = Cast<ABasePlayer>(GetOwner()))
		{
			// Only count healing if health actually increased and wasn't already at max
			if (CurrentHealth > oldHealth && oldHealth < MaxHealth)
			{
				HealingCount++;
				if (UGameInstance* GI = Player->GetGameInstance())
				{
					if (UAchievementSubsystem* AchievementSystem = GI->GetSubsystem<UAchievementSubsystem>())
					{
						AchievementSystem->UpdateAchievementProgress("ACHIEVEMENT_HEAL_MASTER", HealingCount);
						UE_LOG(LogTemp, Warning, TEXT("[Achieve] Player healed - Healing count: %d"), HealingCount);
					}
				}
			}
		}

		BroadcastHealth();
	}
	else                         // taking damage
	{
		const float EffectiveDamage = FMath::Max(0.f, RawDamage - Armor);
		CurrentHealth = FMath::Clamp(CurrentHealth - EffectiveDamage, 0.f, MaxHealth);
		BroadcastHealth();

		UE_LOG(LogTemp, Log,
			TEXT("[%s] Raw %.0f  Armor %.0f  Effective %.0f  HP %.0f"),
			*GetOwner()->GetName(), RawDamage, Armor, EffectiveDamage, CurrentHealth);

		// Reset the no damage tracking when player takes damage
		if (ABasePlayer* Player = Cast<ABasePlayer>(GetOwner()))
		{
			if (Player->DamageSound)
			{
				UGameplayStatics::PlaySoundAtLocation(this, Player->DamageSound, Player->GetActorLocation(),0.5f);
			}
			if (UGameInstance* GI = Player->GetGameInstance())
			{
				if (UAchievementSubsystem* AchievementSystem = GI->GetSubsystem<UAchievementSubsystem>())
				{
					AchievementSystem->PlayerTookDamage();
					UE_LOG(LogTemp, Verbose, TEXT("Player took damage - Starting new no damage tracking session"));
				}
			}
		}
	}

	if (CurrentHealth <= 0.f)
	{
		OnDeath.Broadcast(0.f, MaxHealth);
		// Further cleanup (ragdoll, destroy, asnd stuff) to be handled elsewhere.
	}

	return true;
}
bool UStatComponent::TryConsumeStamina(float Amount)
{
	if (CurrentStamina < Amount) return false;

	CurrentStamina -= Amount;
	BroadcastStamina();
	return true;
}

void UStatComponent::BroadcastHealth()
{
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);

}

void UStatComponent::BroadcastStamina()
{
	OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina);
}

void UStatComponent::ApplySlow(float Durration, float ammount)
{

	if (ACharacter* Char = Cast<ACharacter>(GetOwner()))
	{
		if (Char) {
			if (Char->GetCharacterMovement())
			{
				ABaseCharacter* character = Cast<ABaseCharacter>(GetOwner());
				if (character) {
					character->TurnOnSlowParticle();
				}
				Char->GetCharacterMovement()->MaxWalkSpeed = MovementSpeed * ammount;

				GetWorld()->GetTimerManager().SetTimer(SlowTimerHandle, this, &UStatComponent::EndSlow, Durration, false);
			}
		}
	}

}

void UStatComponent::EndSlow()
{
	if (ACharacter* Char = Cast<ACharacter>(GetOwner()))
	{
		if (Char) {
			if (Char->GetCharacterMovement())
			{
				ABaseCharacter* character = Cast<ABaseCharacter>(GetOwner());
				if (character) {
					character->TurnOffSlowParticle();
				}
				Char->GetCharacterMovement()->MaxWalkSpeed = MovementSpeed;
			}
		}
	}
}

void UStatComponent::StartDot(float Durration, float timeBetweenTicks, float tickDamage)
{
	ABaseCharacter* character = Cast<ABaseCharacter>(GetOwner());
	if (character) {
		character->TurnOnFireParticle();
	}
	CurrentDOTDamage = tickDamage;
	GetWorld()->GetTimerManager().SetTimer(DOTTickTimerHandle, this, &UStatComponent::ApplyDot, timeBetweenTicks, true);

	GetWorld()->GetTimerManager().SetTimer(EndDOTTimerHandle, this, &UStatComponent::EndDot, Durration, false);
}

void UStatComponent::ApplyDot()
{
	ApplyDamage(CurrentDOTDamage);
}



void UStatComponent::EndDot()
{
	ABaseCharacter* character = Cast<ABaseCharacter>(GetOwner());
	if (character) {
		character->TurnOffFireParticle();
	}
	GetWorld()->GetTimerManager().ClearTimer(DOTTickTimerHandle);
}

void UStatComponent::ScaleStats(float Mult)
{
	MaxHealth *= Mult;
	CurrentHealth = MaxHealth;
	Armor *= Mult;
	MovementSpeed *= Mult;
	BroadcastHealth();
}

void UStatComponent::SaveStatComp()
{
	const FString SlotName = TEXT("StatSave");
	const int32 UserIndex = 0;
	USNSSaveGame* SaveGameInstance = Cast<USNSSaveGame>(UGameplayStatics::CreateSaveGameObject(USNSSaveGame::StaticClass()));
	if (SaveGameInstance)
	{
		
		SaveGameInstance->MaxHealth = MaxHealth;

		SaveGameInstance->CurrentStamina = CurrentStamina;
		SaveGameInstance->MaxStamina = MaxStamina;

		SaveGameInstance->MovementSpeed = MovementSpeed;
		SaveGameInstance->Armor = Armor;

		SaveGameInstance->AttackSpeedMult = AttackSpeedMult;
		SaveGameInstance->AbilityCDMult = AbilityCDMult;
		SaveGameInstance->AbilityCostMult = AbilityCostMult;
		SaveGameInstance->DamageBonus = DamageBonus;
		SaveGameInstance->CritChance = CritChance;
		SaveGameInstance->CritDamageMult = CritDamageMult;

		SaveGameInstance->DamageReductionPercent = DamageReductionPercent;
		SaveGameInstance->HealthRegenRate = HealthRegenRate;
		SaveGameInstance->StaminaRegenRate = StaminaRegenRate;
		SaveGameInstance->LifeStealPercent = LifeStealPercent;

		SaveGameInstance->BlockStaminaCostMult = BlockStaminaCostMult;
		SaveGameInstance->DashCDMult = DashCDMult;

		SaveGameInstance->PickupRadius = PickupRadius;

		UGameplayStatics::SaveGameToSlot(SaveGameInstance, SlotName, UserIndex);
		UE_LOG(LogTemp, Log, TEXT("Stats saved"));
	}
}

void UStatComponent::LoadStatComp()
{
	const FString SlotName = TEXT("StatSave");
	const int32 UserIndex = 0;

	if (!UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("No save file found for Stats."));
		return;
	}

	USNSSaveGame* SaveGameInstance = Cast<USNSSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
	if (!SaveGameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load save game from slot."));
		return;
	}
	if (UGameplayStatics::DoesSaveGameExist("StatSave", 0)) {
		MaxHealth = SaveGameInstance->MaxHealth;
		CurrentHealth = MaxHealth; // Reset health to full

		CurrentStamina = SaveGameInstance->CurrentStamina;
		MaxStamina = SaveGameInstance->MaxStamina;
		MovementSpeed = SaveGameInstance->MovementSpeed;
		Armor = SaveGameInstance->Armor;

		AttackSpeedMult = SaveGameInstance->AttackSpeedMult;
		AbilityCDMult = SaveGameInstance->AbilityCDMult;
		AbilityCostMult = SaveGameInstance->AbilityCostMult;
		DamageBonus = SaveGameInstance->DamageBonus;
		CritChance = SaveGameInstance->CritChance;
		CritDamageMult = SaveGameInstance->CritDamageMult;

		DamageReductionPercent = SaveGameInstance->DamageReductionPercent;
		HealthRegenRate = SaveGameInstance->HealthRegenRate;
		StaminaRegenRate = SaveGameInstance->StaminaRegenRate;
		LifeStealPercent = SaveGameInstance->LifeStealPercent;

		BlockStaminaCostMult = SaveGameInstance->BlockStaminaCostMult;
		DashCDMult = SaveGameInstance->DashCDMult;

		PickupRadius = SaveGameInstance->PickupRadius;
	}
}

// Currency functions
bool UStatComponent::AddCurrency(int32 Amount)
{
	if (Amount <= 0)
	{
		return false;
	}

	int32 NewAmount = FMath::Min(CurrentCurrency + Amount, MaxCurrency);
	CurrentCurrency = NewAmount;
	OnCurrencyChanged.Broadcast(CurrentCurrency);


	SaveCurrency();

	UE_LOG(LogTemp, Log, TEXT("[%s] Added %d currency. New total: %d"),
		*GetOwner()->GetName(), Amount, CurrentCurrency);

	if (ABasePlayer* Player = Cast<ABasePlayer>(GetOwner()))
	{
		if (UGameInstance* GI = Player->GetGameInstance())
		{
			if (UAchievementSubsystem* AchievementSystem = GI->GetSubsystem<UAchievementSubsystem>())
			{
				AchievementSystem->TrackCurrencyCollected(Amount);
			}
		}
	}

	return true;
}

bool UStatComponent::RemoveCurrency(int32 Amount)
{
	if (Amount <= 0)
	{
		return false;
	}

	if (CurrentCurrency < Amount)
	{
		return false;
	}

	CurrentCurrency -= Amount;
	OnCurrencyChanged.Broadcast(CurrentCurrency);


	SaveCurrency();

	UE_LOG(LogTemp, Log, TEXT("[%s] Removed %d currency. New total: %d"),
		*GetOwner()->GetName(), Amount, CurrentCurrency);

	return true;
}

bool UStatComponent::HasEnoughCurrency(int32 Amount) const
{
	return CurrentCurrency >= Amount;
}

bool UStatComponent::TryPurchase(int32 Cost, const FString& ItemName)
{
	bool Success = HasEnoughCurrency(Cost);

	if (Success)
	{
		RemoveCurrency(Cost);

		UE_LOG(LogTemp, Log, TEXT("[%s] Purchased %s for %d currency. New total: %d"),
			*GetOwner()->GetName(), *ItemName, Cost, CurrentCurrency);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Failed to purchase %s for %d currency. Current: %d"),
			*GetOwner()->GetName(), *ItemName, Cost, CurrentCurrency);
	}

	return Success;
}

void UStatComponent::ResetCurrency()
{
	CurrentCurrency = StartingCurrency;
	OnCurrencyChanged.Broadcast(CurrentCurrency);

	UE_LOG(LogTemp, Log, TEXT("[%s] Currency reset to starting amount: %d"),
		*GetOwner()->GetName(), CurrentCurrency);
}

void UStatComponent::SaveCurrency()
{
	USNSSaveGame* SaveGameInstance = Cast<USNSSaveGame>(UGameplayStatics::CreateSaveGameObject(USNSSaveGame::StaticClass()));
	if (SaveGameInstance)
	{
		
		if (UGameplayStatics::DoesSaveGameExist("CurrencySave", 0))
		{
			USNSSaveGame* ExistingSave = Cast<USNSSaveGame>(UGameplayStatics::LoadGameFromSlot("CurrencySave", 0));
			if (ExistingSave)
			{
				SaveGameInstance->SavedAchievements = ExistingSave->SavedAchievements;
			}
		}

		SaveGameInstance->SavedCurrency = CurrentCurrency;
		UGameplayStatics::SaveGameToSlot(SaveGameInstance, "CurrencySave", 0);

		UE_LOG(LogTemp, Log, TEXT("Currency saved: %d"), CurrentCurrency);
	}
}

void UStatComponent::LoadCurrency()
{
	if (UGameplayStatics::DoesSaveGameExist("CurrencySave", 0))
	{
		USNSSaveGame* SaveGameInstance = Cast<USNSSaveGame>(UGameplayStatics::LoadGameFromSlot("CurrencySave", 0));
		if (SaveGameInstance)
		{
			CurrentCurrency = SaveGameInstance->SavedCurrency;
			OnCurrencyChanged.Broadcast(CurrentCurrency);

			UE_LOG(LogTemp, Log, TEXT("Currency loaded: %d"), CurrentCurrency);
		}
	}
	else
	{
		
		CurrentCurrency = StartingCurrency;
		OnCurrencyChanged.Broadcast(CurrentCurrency);
		UE_LOG(LogTemp, Log, TEXT("No currency save found, using starting currency: %d"), StartingCurrency);
	}
}


void UStatComponent::ApplyModifier(const FStatModifier& Mod)
{
	switch (Mod.Stat)
	{
	case ESNSStatType::HealthMax:
		if (Mod.Operation == EModOp::Add) { MaxHealth += Mod.Value; }
		else { MaxHealth *= Mod.Value; }
		break;

	case ESNSStatType::StaminaMax:
		if (Mod.Operation == EModOp::Add) { MaxStamina += Mod.Value; }
		else { MaxStamina *= Mod.Value; }
		break;

	case ESNSStatType::MoveSpeed:
		if (Mod.Operation == EModOp::Add) { MovementSpeed += Mod.Value; }
		else { MovementSpeed *= Mod.Value; }
		break;

	case ESNSStatType::Armor:
		if (Mod.Operation == EModOp::Add) { Armor += Mod.Value; }
		else { Armor *= Mod.Value; }
		break;

	case ESNSStatType::HealthRegen:
		(Mod.Operation == EModOp::Add) ? HealthRegenRate += Mod.Value : HealthRegenRate *= Mod.Value;
		break;

	case ESNSStatType::StaminaRegen:
		(Mod.Operation == EModOp::Add) ? StaminaRegenRate += Mod.Value : StaminaRegenRate *= Mod.Value;
		break;

	case ESNSStatType::AttackSpeed:
		(Mod.Operation == EModOp::Add) ? AttackSpeedMult += Mod.Value : AttackSpeedMult *= Mod.Value;
		break;

	case ESNSStatType::AbilityCooldown:
		(Mod.Operation == EModOp::Add) ? AbilityCDMult += Mod.Value : AbilityCDMult *= Mod.Value;
		break;

	case ESNSStatType::AbilityCost:
		(Mod.Operation == EModOp::Add) ? AbilityCostMult += Mod.Value : AbilityCostMult *= Mod.Value;
		break;

	case ESNSStatType::DamageBonus:
		(Mod.Operation == EModOp::Add) ? DamageBonus += Mod.Value : DamageBonus *= Mod.Value;
		break;

	case ESNSStatType::CritChance:
		(Mod.Operation == EModOp::Add) ? CritChance += Mod.Value : CritChance *= Mod.Value;
		break;

	case ESNSStatType::CritDamage:
		(Mod.Operation == EModOp::Add) ? CritDamageMult += Mod.Value : CritDamageMult *= Mod.Value;
		break;

	case ESNSStatType::BlockStaminaCost:
		(Mod.Operation == EModOp::Add) ? BlockStaminaCostMult += Mod.Value : BlockStaminaCostMult *= Mod.Value;
		break;

	case ESNSStatType::DashCooldown:
		(Mod.Operation == EModOp::Add) ? DashCDMult += Mod.Value : DashCDMult *= Mod.Value;
		break;

	case ESNSStatType::LifeSteal:
		(Mod.Operation == EModOp::Add) ? LifeStealPercent += Mod.Value : LifeStealPercent *= Mod.Value;
		break;

	case ESNSStatType::DamageReduction:
		(Mod.Operation == EModOp::Add) ? DamageReductionPercent += Mod.Value : DamageReductionPercent *= Mod.Value;
		break;

	case ESNSStatType::PickupRadius:
		(Mod.Operation == EModOp::Add) ? PickupRadius += Mod.Value : PickupRadius *= Mod.Value;
		break;
	}
}
void UStatComponent::ApplyModifiers(const TArray<FStatModifier>& Mods)
{
	for (const FStatModifier& M : Mods) { ApplyModifier(M); }
}

void UStatComponent::AddKills(int32 Amount)
{
	if (Amount <= 0) return;
	LifetimeKills += Amount;
	UE_LOG(LogTemp, Log, TEXT("[%s] LifetimeKills = %d"),
		*GetOwner()->GetName(), LifetimeKills);
}




//Coming soon...:)
//Attack Speed 
//Damage ? (for player we will need this to be based ont eh current weapon but for enemies we need this to be set on spawn so i put it here with soem others)
//Critical Hit Chance ?
//Critical Hit Damage ?
//Armor Penetration ?
//Bleed ?

//Additionally we will need to add a SAVE and LOAD system for these stats. For between levels from the Carlos' suggestions. 