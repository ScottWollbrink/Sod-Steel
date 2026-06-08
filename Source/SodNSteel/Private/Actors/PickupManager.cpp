//#include "Actors/PickupManager.h"
//#include "Actors/Pickup.h"
//#include "Actors/BasePlayer.h"
//#include "Engine/World.h"
//#include "Kismet/KismetMathLibrary.h"
//
//APickupManager::APickupManager()
//{
//    PrimaryActorTick.bCanEverTick = true;
//}
//
//void APickupManager::BeginPlay()
//{
//    Super::BeginPlay();
//}
//
//void APickupManager::Tick(float DeltaTime)
//{
//    Super::Tick(DeltaTime);
//
//    CleanupDestroyedPickups();
//}
//
//APickup* APickupManager::SpawnPickup(TSubclassOf<APickup> PickupClass, const FVector& Location, const FRotator& Rotation)
//{
//    if (!PickupClass)
//    {
//        return nullptr;
//    }
//
//    UWorld* World = GetWorld();
//    if (!World)
//    {
//        return nullptr;
//    }
//
//    FActorSpawnParameters SpawnParams;
//    SpawnParams.Owner = this;
//    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
//
//    APickup* NewPickup = World->SpawnActor<APickup>(PickupClass, Location, Rotation, SpawnParams);
//    if (NewPickup)
//    {
//        SpawnedPickups.Add(NewPickup);
//    }
//    return NewPickup;
//}
//
//APickup* APickupManager::SpawnHealthPickup(TSubclassOf<APickup> PickupClass, const FVector& Location, float HealthAmount)
//{
//    TSubclassOf<APickup> ClassToSpawn = PickupClass ? PickupClass : DefaultHealthPickupClass;
//    if (!ClassToSpawn)
//    {
//        return nullptr;
//    }
//
//    APickup* NewPickup = SpawnPickup(ClassToSpawn, Location);
//    if (NewPickup)
//    {
//        NewPickup->HealthAmount = HealthAmount;
//    }
//    return NewPickup;
//}
//
//APickup* APickupManager::SpawnDamageBoostPickup(TSubclassOf<APickup> PickupClass, const FVector& Location, float BoostMultiplier, float Duration)
//{
//    TSubclassOf<APickup> ClassToSpawn = PickupClass ? PickupClass : DefaultDamageBoostPickupClass;
//    if (!ClassToSpawn)
//    {
//        return nullptr;
//    }
//
//    APickup* NewPickup = SpawnPickup(ClassToSpawn, Location);
//    if (NewPickup)
//    {
//        NewPickup->DamageBoostMultiplier = BoostMultiplier;
//        NewPickup->BoostDuration = Duration;
//    }
//    return NewPickup;
//}
//
//APickup* APickupManager::SpawnCollectiblePickup(TSubclassOf<APickup> PickupClass, const FVector& Location, const FString& Message)
//{
//    TSubclassOf<APickup> ClassToSpawn = PickupClass ? PickupClass : DefaultCollectiblePickupClass;
//    if (!ClassToSpawn)
//    {
//        return nullptr;
//    }
//
//    APickup* NewPickup = SpawnPickup(ClassToSpawn, Location);
//    if (NewPickup)
//    {
//        NewPickup->bIsCollectible = true;
//        NewPickup->CollectibleMessage = Message;
//    }
//    return NewPickup;
//}
//
//TArray<APickup*> APickupManager::GetActivePickups() const
//{
//    TArray<APickup*> ActivePickups;
//    for (APickup* Pickup : SpawnedPickups)
//    {
//        if (Pickup && Pickup->IsActive())
//        {
//            ActivePickups.Add(Pickup);
//        }
//    }
//    return ActivePickups;
//}
//
//void APickupManager::DeactivateAllPickups()
//{
//    for (APickup* Pickup : SpawnedPickups)
//    {
//        if (Pickup && Pickup->IsActive())
//        {
//            Pickup->SetActive(false);
//        }
//    }
//}
//
//void APickupManager::OnPickupCollected(APickup* Pickup, ABasePlayer* Player)
//{
//    if (Pickup && Player)
//    {
//        Pickup->WasCollected(Player);
//    }
//}
//
//void APickupManager::CleanupDestroyedPickups()
//{
//    for (int32 i = SpawnedPickups.Num() - 1; i >= 0; i--)
//    {
//        if (!SpawnedPickups[i] || SpawnedPickups[i]->IsPendingKill())
//        {
//            SpawnedPickups.RemoveAt(i);
//        }
//    }
//}
//
//
//
//TSubclassOf<APickup> APickupManager::GetRandomPickupClass() const
//{
//    if (PickupClasses.Num() > 0)
//    {
//        int32 RandomIndex = FMath::RandRange(0, PickupClasses.Num() - 1);
//        return PickupClasses[RandomIndex];
//    }
//
//    
//    TArray<TSubclassOf<APickup>> AvailableClasses;
//    if (DefaultHealthPickupClass) AvailableClasses.Add(DefaultHealthPickupClass);
//    if (DefaultDamageBoostPickupClass) AvailableClasses.Add(DefaultDamageBoostPickupClass);
//    if (DefaultCollectiblePickupClass) AvailableClasses.Add(DefaultCollectiblePickupClass);
//
//    if (AvailableClasses.Num() > 0)
//    {
//        int32 RandomIndex = FMath::RandRange(0, AvailableClasses.Num() - 1);
//        return AvailableClasses[RandomIndex];
//    }
//
//    return nullptr;
//}
//
//APickup* APickupManager::SpawnRandomPickup(const FVector& Location)
//{
//    TSubclassOf<APickup> RandomClass = GetRandomPickupClass();
//    if (!RandomClass)
//    {
//        UE_LOG(LogTemp, Warning, TEXT("No pickup classes available to spawn"));
//        return nullptr;
//    }
//
//    APickup* NewPickup = nullptr;
//
//    
//    int32 PickupType = FMath::RandRange(0, 2);
//    switch (PickupType)
//    {
//    case 0: 
//        NewPickup = SpawnHealthPickup(RandomClass, Location, DefaultHealthAmount);
//        break;
//
//    case 1: 
//        NewPickup = SpawnDamageBoostPickup(RandomClass, Location, DefaultBoostMultiplier, DefaultBoostDuration);
//        break;
//
//    case 2: 
//        NewPickup = SpawnCollectiblePickup(RandomClass, Location, FString::Printf(TEXT("Collectible %d"), FMath::RandRange(1, 100)));
//        break;
//    }
//
//    return NewPickup;
//}
//
//void APickupManager::SpawnRandomPickups(int32 Count, const TArray<FVector>& PossibleLocations)
//{
//    if (PossibleLocations.Num() == 0 || Count <= 0)
//    {
//        return;
//    }
//
//   
//    TArray<FVector> AvailableLocations = PossibleLocations;
//
//    
//    for (int32 i = 0; i < Count && AvailableLocations.Num() > 0; i++)
//    {
//        
//        int32 LocationIndex = FMath::RandRange(0, AvailableLocations.Num() - 1);
//        FVector SpawnLocation = AvailableLocations[LocationIndex];
//
//       
//        AvailableLocations.RemoveAt(LocationIndex);
//
//        
//        SpawnRandomPickup(SpawnLocation);
//    }
//}
//
//void APickupManager::SpawnRandomPickupsInArea(int32 Count, const FVector& AreaCenter, float Radius)
//{
//    if (Count <= 0 || Radius <= 0.0f)
//    {
//        return;
//    }
//
//    for (int32 i = 0; i < Count; i++)
//    {
//
//        FVector RandomDirection = FMath::VRand();
//        RandomDirection.Z = 0.0f; 
//        RandomDirection.Normalize();
//
//        float RandomDistance = FMath::Sqrt(FMath::FRand()) * Radius; 
//        FVector SpawnLocation = AreaCenter + RandomDirection * RandomDistance;
//
//        
//        SpawnRandomPickup(SpawnLocation);
//    }
//}
//
//void APickupManager::SpawnRandomPickupsInBox(int32 Count, const FVector& BoxOrigin, const FVector& BoxExtent)
//{
//    if (Count <= 0)
//    {
//        return;
//    }
//
//    for (int32 i = 0; i < Count; i++)
//    {
//       
//        FVector RandomPoint = UKismetMathLibrary::RandomPointInBoundingBox(BoxOrigin, BoxExtent);
//
//        
//        SpawnRandomPickup(RandomPoint);
//    }
//}