// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Damage_Trap.generated.h"

UCLASS()
class SODNSTEEL_API ADamage_Trap : public AActor
{

	GENERATED_BODY()

public:
	
	ADamage_Trap();

protected:
	
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class USphereComponent* DamageCollisionSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class USphereComponent* TriggerCollisionSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UStaticMeshComponent* TrapMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap Properties")
	float DamageAmount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap Properties")
	bool bIsActive;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap Properties")
	float DamageCooldown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap Properties")
	float TriggerRadius;

	bool bCanDamage;
	FTimerHandle DamageCooldownTimer;

	UFUNCTION()
	void OnTrapTriggered(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnPlayerEnterTrigger(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnPlayerExitTrigger(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UFUNCTION(BlueprintNativeEvent)
	void ApplyDamage(class ABasePlayer* Player);
	virtual void ApplyDamage_Implementation(class ABasePlayer* Player);

	UFUNCTION()
	void ResetDamageCooldown();

public:
	
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "Trap")
	bool IsActive() const;

	UFUNCTION(BlueprintCallable, Category = "Trap")
	void SetActive(bool NewActiveState);
};