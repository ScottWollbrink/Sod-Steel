//#pragma once
//
//#include "CoreMinimal.h"
//#include "GameFramework/Actor.h"
//#include "PickupManager.generated.h"
//
//class APickup;
//class ABasePlayer;
//UCLASS()
//class SODNSTEEL_API APickupManager : public AActor
//{
//    GENERATED_BODY()
//
//public:
//    APickupManager();
//    virtual void BeginPlay() override;
//    virtual void Tick(float DeltaTime) override;
//
//    UFUNCTION(BlueprintCallable, Category = "Pickup")
//    APickup* SpawnPickup(TSubclassOf<APickup> PickupClass, const FVector& Location, const FRotator& Rotation = FRotator::ZeroRotator);
//
//    UFUNCTION(BlueprintCallable, Category = "Pickup")
//    APickup* SpawnHealthPickup(TSubclassOf<APickup> PickupClass, const FVector& Location, float HealthAmount);
//
//    UFUNCTION(BlueprintCallable, Category = "Pickup")
//    APickup* SpawnDamageBoostPickup(TSubclassOf<APickup> PickupClass, const FVector& Location, float BoostMultiplier, float Duration);
//
//    UFUNCTION(BlueprintCallable, Category = "Pickup")
//    APickup* SpawnCollectiblePickup(TSubclassOf<APickup> PickupClass, const FVector& Location, const FString& Message);
//
//    UFUNCTION(BlueprintCallable, Category = "Pickup")
//    TArray<APickup*> GetActivePickups() const;
//
//    UFUNCTION(BlueprintCallable, Category = "Pickup")
//    void DeactivateAllPickups();
//
//    UFUNCTION(BlueprintCallable, Category = "Pickup")
//    void OnPickupCollected(APickup* Pickup, ABasePlayer* Player);
//
//  
//    UFUNCTION(BlueprintCallable, Category = "Pickup")
//    void SpawnRandomPickups(int32 Count, const TArray<FVector>& PossibleLocations);
//
//    UFUNCTION(BlueprintCallable, Category = "Pickup")
//    void SpawnRandomPickupsInArea(int32 Count, const FVector& AreaCenter, float Radius);
//
//    UFUNCTION(BlueprintCallable, Category = "Pickup")
//    void SpawnRandomPickupsInBox(int32 Count, const FVector& BoxOrigin, const FVector& BoxExtent);
//
//private:
//    UPROPERTY()
//    TArray<APickup*> SpawnedPickups;
//
//    void CleanupDestroyedPickups();
//
//   
//    TSubclassOf<APickup> GetRandomPickupClass() const;
//
// 
//    APickup* SpawnRandomPickup(const FVector& Location);
//
//public:
//    UPROPERTY(EditDefaultsOnly, Category = "Pickup")
//    TSubclassOf<APickup> DefaultHealthPickupClass;
//
//    UPROPERTY(EditDefaultsOnly, Category = "Pickup")
//    TSubclassOf<APickup> DefaultDamageBoostPickupClass;
//
//    UPROPERTY(EditDefaultsOnly, Category = "Pickup")
//    TSubclassOf<APickup> DefaultCollectiblePickupClass;
//
//  
//    UPROPERTY(EditDefaultsOnly, Category = "Pickup")
//    TArray<TSubclassOf<APickup>> PickupClasses;
//
//    
//    UPROPERTY(EditDefaultsOnly, Category = "Pickup")
//    float DefaultHealthAmount = 25.0f;
//
//    UPROPERTY(EditDefaultsOnly, Category = "Pickup")
//    float DefaultBoostMultiplier = 1.5f;
//
//    UPROPERTY(EditDefaultsOnly, Category = "Pickup")
//    float DefaultBoostDuration = 10.0f;
//};