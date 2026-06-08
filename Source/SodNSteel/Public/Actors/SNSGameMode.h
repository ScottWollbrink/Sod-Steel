// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Actors/AchievementSubsystem.h"
#include "SNSGameMode.generated.h"
class AEnemySpawnManager;
/**
 * 
 */
UCLASS()
class SODNSTEEL_API ASNSGameMode : public AGameModeBase
{
	GENERATED_BODY()
public:
	ASNSGameMode();
	void StartPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float LevelDuration = 480.f;							 // 8 min default MAKE THIS MATCH OUR TIMER PER LEVEL FOR NOW>.. WILL NEED TO AMKE TIMER INTO FUCTION LATER. CappaS

	UPROPERTY(BlueprintReadOnly)
	float TimeRemaining = 0.f;

	FORCEINLINE int32 GetNumEnemiesAlive() const { return NumberOfEnemies; }
	FORCEINLINE float GetTimeRemaining()  const { return TimeRemaining; }

	UFUNCTION()
	void RemoveEnemy(AActor* DestroyedActor);
	UFUNCTION()
	void AddEnemy(AActor* EnemyActor);

	AEnemySpawnManager* EnemySpawnManager = nullptr;
	void AdvanceClock();

protected:
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<AActor> BaseCharacterClass;
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UUserWidget> ResultsWidgetClass;
	
	class ABasePlayer* CurrentPlayer;
	UPROPERTY()
	class UResultsWidget* ResultsWidgetObject;

	UFUNCTION() void HandleCountdownExpired();

private:
	int NumberOfEnemies;
	class USNSGameInstance* GameInstance;

	// ---------- timer & boss ----------
	FTimerHandle LevelTimerHandle;
	bool BossSpawned = false;

	

	UFUNCTION()
	void RemovePlayer();

	UAchievementSubsystem* AchievementSubsystem; int32 EnemiesDefeatedThisRun = 0;

	bool bHasCheckedGrassAchievements = false;
};
