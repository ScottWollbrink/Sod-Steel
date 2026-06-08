#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Sound/SoundBase.h"
#include "Pickup.generated.h"
class ABasePlayer;

UCLASS()
class SODNSTEEL_API APickup : public AActor
{

	GENERATED_BODY()
public:
	APickup();


protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Default")
	class USphereComponent* CollisionSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Default")
	class UStaticMeshComponent* PickupMesh;

	UFUNCTION()
	void OnPickupCollected(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void DisplayPickupMessage(const FString& Message, float DisplayTime = 2.0f);

	// Magnetic pickup properties
	UPROPERTY()
	ABasePlayer* TargetPlayer;

	UPROPERTY()
	bool bIsMovingToPlayer;


public:
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Default")
	float HealthAmount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Default")
	float DamageBoostMultiplier;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Default")
	float BoostDuration;

	// Currency amount to give when collected
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Currency")
	int32 CurrencyAmount;

	// Whether this pickup is a currency pickup
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Currency")
	bool bIsCurrencyPickup;

	// Custom message to display when collecting currency
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Currency", meta = (EditCondition = "bIsCurrencyPickup"))
	FString CurrencyMessage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Default")
	bool bIsActive;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collectible")
	bool bIsCollectible;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collectible", meta = (EditCondition = "bIsCollectible"))
	FString CollectibleMessage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collectible", meta = (EditCondition = "bIsCollectible"))
	FLinearColor MessageColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collectible", meta = (EditCondition = "bIsCollectible"))
	float MessageDisplayTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* PickupSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* CurrencyPickupSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* HealthPickupSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* CollectiblePickupSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	float AudioVolumeMultiplier;

	// Magnetic pickup properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Magnetic Pickup")
	bool bEnableMagneticPickup;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Magnetic Pickup", meta = (EditCondition = "bEnableMagneticPickup"))
	float MagneticRange;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Magnetic Pickup", meta = (EditCondition = "bEnableMagneticPickup"))
	float MagneticSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Magnetic Pickup", meta = (EditCondition = "bEnableMagneticPickup"))
	float MagneticAcceleration;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Magnetic Pickup", meta = (EditCondition = "bEnableMagneticPickup"))
	bool bDebugMagneticRange;

	UFUNCTION(BlueprintNativeEvent, Category = "Default")
	void WasCollected(ABasePlayer* Player);
	virtual void WasCollected_Implementation(ABasePlayer* Player);

	UFUNCTION(BlueprintPure, Category = "Default")
	bool IsActive() const;

	UFUNCTION(BlueprintCallable, Category = "Pickup")
	void SetActive(bool NewActiveState);

	// Check if player is in magnetic range
	void CheckForPlayerInRange();

	// Move pickup towards player
	void MoveTowardsPlayer(float DeltaTime);

private:
	// Helper function to play pickup audio
	void PlayPickupAudio();
};