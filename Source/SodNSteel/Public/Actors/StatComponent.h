// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Widgets/StatEnums.h"
#include "StatComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStatChanged, float, NewValue, float, MaxValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCurrencyChangeDelegate, int, NewValue);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SODNSTEEL_API UStatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets start values
	UStatComponent();

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void ScaleStats(float Mult);

	UFUNCTION()
	void SaveStatComp();

	UFUNCTION()
	void LoadStatComp();

	/* ------------ Health ------------ */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Health", meta = (ClampMin = "0"))
	float MaxHealth = 100.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats|Health")
	float CurrentHealth;

	/* ------------ Stamina ----------- */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Stamina", meta = (ClampMin = "0"))
	float MaxStamina = 100.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats|Stamina")
	float CurrentStamina;

	/* ------------ Movement speed ---- */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Movement", meta = (ClampMin = "0"))
	float MovementSpeed = 600.f;                                                                      // push this into CharacterMovement

	/* ------------ Armor ------------- */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Defense", meta = (ClampMin = "0"))
	float Armor = 0.f;                // Flat reduction for now

	/*----------opther node updates------------ - */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Combat")
	float AttackSpeedMult = 1.f;             // 1.0 = no change

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Combat")
	float AbilityCDMult = 1.f;               // 1.0 = no change

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Combat")
	float AbilityCostMult = 1.f;             // stamina / mana costs

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Combat")
	float DamageBonus = 0.f;                 // flat bonus added to every hit

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Combat")
	float CritChance = 0.f;                  // in percent  (e.g. 5 = +5%)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Combat")
	float CritDamageMult = 1.f;              // 1.5 = +50% dmg

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Defense")
	float DamageReductionPercent = 0.f;      // 0-1   (0.1 = 10%)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Regen")
	float HealthRegenRate = 0.f;             // hp / sec

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Regen")
	float StaminaRegenRate = 0.f;            // stam / sec

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Defense")
	float LifeStealPercent = 0.f;            // 0-1     (0.05 = 5%)

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Mobility")
	float BlockStaminaCostMult = 1.f;        // 1.0 = default cost

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Mobility")
	float DashCDMult = 1.f;                  // 1.0 = default cooldown

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Utility")
	float PickupRadius = 100.f;              


	/* ------------ Progress (permanent) ---------- */
	/** Total enemies killed across all runs */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats|Progress")
	int32 LifetimeKills = 0;

	/** Increment the counter (call when an enemy dies) */
	UFUNCTION(BlueprintCallable, Category = "Stats|Progress")
	void AddKills(int32 Amount = 1);

	/** Quick getter for Blueprints / other C++ */
	UFUNCTION(BlueprintPure, Category = "Stats|Progress")
	FORCEINLINE int32 GetLifetimeKills() const { return LifetimeKills; }



	/* ------------ Currency ---------- */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Currency", meta = (ClampMin = "0"))
	int32 MaxCurrency = 999999;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Stats|Currency")
	int32 CurrentCurrency = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats|Currency", meta = (ClampMin = "0"))
	int32 StartingCurrency = 25;

	UFUNCTION(BlueprintCallable, Category = "Stats|Currency")
	void SaveCurrency();

	
	UFUNCTION(BlueprintCallable, Category = "Stats|Currency")
	void LoadCurrency();

	/* --------- Delegates ------------ */
	UPROPERTY(BlueprintAssignable, Category = "Delegates")
	FOnStatChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Delegates")
	FOnStatChanged OnStaminaChanged;

	UPROPERTY(BlueprintAssignable, Category = "Delegates")
	FOnStatChanged OnDeath;

	UPROPERTY(BlueprintAssignable, Category = "Delegates")
	FCurrencyChangeDelegate OnCurrencyChanged;

	/* ------------ API --------------- */
	// Returns if actually took damage (Also dfg check for dead). */
	UFUNCTION(BlueprintCallable, Category = "Stats")
	bool ApplyDamage(float RawDamage);

	/** Try to consume stamina. Returns true on success. */
	UFUNCTION(BlueprintCallable, Category = "Stats")
	bool TryConsumeStamina(float Amount);

	/** Add currency to the player. Returns true on success. */
	UFUNCTION(BlueprintCallable, Category = "Stats|Currency")
	bool AddCurrency(int32 Amount);

	/** Remove currency from the player. Returns true on success. */
	UFUNCTION(BlueprintCallable, Category = "Stats|Currency")
	bool RemoveCurrency(int32 Amount);

	/** Check if the player has enough currency. */
	UFUNCTION(BlueprintPure, Category = "Stats|Currency")
	bool HasEnoughCurrency(int32 Amount) const;

	/** Attempt to make a purchase. Returns true if successful. */
	UFUNCTION(BlueprintCallable, Category = "Stats|Currency")
	bool TryPurchase(int32 Cost, const FString& ItemName);

	/** Reset currency to starting amount. */
	UFUNCTION(BlueprintCallable, Category = "Stats|Currency")
	void ResetCurrency();

	/** Get the current currency amount. */
	UFUNCTION(BlueprintPure, Category = "Stats|Currency")
	int32 GetCurrentCurrency() const { return CurrentCurrency; }

	void BroadcastHealth();

	void ApplyModifier(const FStatModifier& Mod);
	void ApplyModifiers(const TArray<FStatModifier>& Mods);

protected:
	virtual void BeginPlay() override;

	// Handles engine damage events, projectile/melee can use UE dmg.
	UFUNCTION()
	void HandleTakeAnyDamage(AActor* DamagedActor, float Damage,
		const class UDamageType* DamageType,
		class AController* InstigatedBy, AActor* DamageCauser);

private:
	void BroadcastStamina();

	void ApplySlow(float Durration, float ammount);
	void EndSlow();

	void StartDot(float Durration, float timeBetweenTicks, float tickDamage);
	void ApplyDot();
	void EndDot();

	UPROPERTY()
	int32 HealingCount = 0;

	UPROPERTY()
	float LastBroadcastHealth = 0.0f;

	FTimerHandle SlowTimerHandle;
	FTimerHandle DOTTickTimerHandle;
	FTimerHandle EndDOTTimerHandle;

	float CurrentDOTDamage;
};