// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "AchievementSubsystem.generated.h"

USTRUCT(BlueprintType)
struct FAchievementData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    FString ID;

    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    FString Title;

    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    FString Description;

    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    UTexture2D* Icon = nullptr;

    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    bool bUnlocked = false;

    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    float Progress = 0.0f;

    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    float ProgressRequired = 1.0f;

    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    bool bHidden = false; // For secret achievements
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAchievementUnlockedDelegate, const FAchievementData&, Achievement);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FAchievementProgressUpdatedDelegate, const FAchievementData&, Achievement, float, Progress);

/**
 * Subsystem for managing game achievements in SodnSteel
 */

class UAchivementWidget;

UCLASS()
class SODNSTEEL_API UAchievementSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:

   
    
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;
    
   
    UFUNCTION(BlueprintCallable, Category = "Achievements")
    void UnlockAchievement(const FString& AchievementID);

    
    UFUNCTION(BlueprintCallable, Category = "Achievements")
    void UpdateAchievementProgress(const FString& AchievementID, float Progress);

   
    UFUNCTION(BlueprintCallable, Category = "Achievements")
    TArray<FAchievementData> GetAllAchievements() const;

    // Get a specific achievement
    UFUNCTION(BlueprintCallable, Category = "Achievements")
    FAchievementData GetAchievement(const FString& AchievementID) const;

    // Check if an achievement is unlocked
    UFUNCTION(BlueprintCallable, Category = "Achievements")
    bool IsAchievementUnlocked(const FString& AchievementID) const;

    
    UFUNCTION(BlueprintCallable, Category = "Achievements")
    void SaveAchievements();

    
    UFUNCTION(BlueprintCallable, Category = "Achievements")
    void LoadAchievements();

    void TrackConsoleCommandUsed();

    
    UPROPERTY(BlueprintAssignable, Category = "Achievements")
    FAchievementUnlockedDelegate OnAchievementUnlocked;

    UPROPERTY(BlueprintAssignable, Category = "Achievements")
    FAchievementProgressUpdatedDelegate OnAchievementProgressUpdated;

    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<UAchivementWidget> AchievementNotificationWidgetClass;

    UPROPERTY() 
    bool bIsDisplayingAchievement = false;

    void StartNoDamageTracking();
    void PlayerTookDamage();
    void UpdateNoDamageTimer(float DeltaTime);
    void CheckSurvivalistAchievement(bool bDefeatedBoss);
    void IncrementEnemyDefeatCount();
    void ResetEnemyDefeatCount();

    void CheckNoGrassTouchedAchievement(); void ResetGrassTouchTracking();

    void TrackCurrencyCollected(int32 Amount);

    void CheckAchievementHunter();
    void TrackAbilityUsed();
    void FailNoAbilityAchievement();
    void CheckNoAbilityAchievement();
    void ResetAbilityTracking();
    void StartLevelDamageTracking();
    void EndLevelWithoutDamage();

private:
    
    UPROPERTY()
    TMap<FString, FAchievementData> Achievements;

   
    void InitializeAchievements();

    float NoDamageTimer = 0.0f;
    bool bIsTrackingNoDamage = false;
    bool bAchieved10Seconds = false;
    bool bAchieved30Seconds = false;
    bool bAchieved60Seconds = false;
    bool bHasUnlocked10SecondsThisSession = false;
    bool bHasUnlocked30SecondsThisSession = false;
    bool bHasUnlocked60SecondsThisSession = false;
    UPROPERTY()
    int32 EnemyDefeatCount = 0;
    bool bBossFightStarted = false;
    float GameStartTime = 0.0f;
    bool bHasCheckedNoGrassAchievement = false;
    UPROPERTY()
    int32 AbilityUseCount = 0;
    bool bHasUsedAbility = false;
    bool bLevelStarted = false; 
    bool bTookDamageThisLevel = false;
};