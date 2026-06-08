// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseProjectile.generated.h"

UCLASS()
class SODNSTEEL_API ABaseProjectile : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseProjectile();

	// To set damage when projectile is made by weapon
	void SetDamage(float WeaponDamage);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effect|Slow")
	bool HasSlowEffect = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effect|Slow")
	float SlowDurration = 1.f;

	// for a percent slow
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effect|Slow")
	float SlowAmmount = 0.4f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effect|DOT")
	bool HasDOT = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effect|DOT")
	float DOTDurration = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effect|DOT")
	float DOTTimePerTick = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effect|DOT")
	float DOTTickDamage = 3.f;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	class UStaticMeshComponent* Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly);
	class UProjectileMovementComponent* ProjectileMovement;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float Damage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float TimeTillDestroy = 5.f;
private:
	UFUNCTION()
	virtual void HandleOverLap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	AController* OwnerController;

	

};
