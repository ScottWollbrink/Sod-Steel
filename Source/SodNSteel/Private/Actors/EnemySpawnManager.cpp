// Fill out your copyright notice in the Description page of Project Settings.

#include "Actors/EnemySpawnManager.h"
#include "Actors/EnemySpawnPoint.h"
#include "EngineUtils.h"
#include "Actors/SNSGameMode.h"
#include "Actors/BaseCharacter.h"
#include "Actors/StatComponent.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"
#include "Widgets/PlayerHUD.h"        
#include "Widgets/CountdownTimer.h" 
#include "Actors/BasePlayer.h" 

AEnemySpawnManager::AEnemySpawnManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AEnemySpawnManager::BeginPlay()
{
	Super::BeginPlay();

	// cache all placed spawn points .... placed them all in the level can add more once tested.
	for (TActorIterator<AEnemySpawnPoint> It(GetWorld()); It; ++It)
		SpawnPoints.Add(*It);

	GameMode = Cast<ASNSGameMode>(GetWorld()->GetAuthGameMode());

	if (GameMode)
	{
		if (ABasePlayer* Player = Cast<ABasePlayer>(UGameplayStatics::GetPlayerPawn(this, 0)))
		{
			if (UPlayerHUD* HUD = Player->GetHUD())
			{
				CountdownTimer = Cast<UCountdownTimer>(
					HUD->GetWidgetFromName(TEXT("BossTimer")));

				if (CountdownTimer)
				{
					InitialHUDTime = CountdownTimer->GetCurrentTime();
					UE_LOG(LogTemp, Log, TEXT("[SpawnMgr] Found CountdownTimer, start %.0f s"),
						InitialHUDTime);
				}
				else
				{
					UE_LOG(LogTemp, Warning,
						TEXT("[SpawnMgr] CountdownTimer widget not found — fallback to GameMode"));
				}
			}
		}
	}

	// begin repeating spawn timer
	GetWorldTimerManager().SetTimer(StartTimer, this, &AEnemySpawnManager::CountdownStart, 0.25f, true); 


}

void AEnemySpawnManager::SpawnEnemy()
{
	if (!GameMode || SpawnPoints.IsEmpty()) return;

	if (GameMode->GetNumEnemiesAlive() >= MaxConcurrentEnemies) return;

	// 1 -> 0 over the level
	float t;
	if (!CountdownTimer || !CountdownTimer->IsActive())
	{
		return;
	}

	if (CountdownTimer)
	{
		const float Elapsed = InitialHUDTime - CountdownTimer->GetCurrentTime();
		t = Elapsed / InitialHUDTime;
	}
	else
	{
		// fallback – old logic
		t = GameMode ? 1.f - (GameMode->GetTimeRemaining() / GameMode->LevelDuration) : 1.f;
	}

	UE_LOG(LogTemp, Log, TEXT("[SpawnMgr] t = %.2f  remaining = %.0f"),t, GameMode->GetTimeRemaining());

	int32 NumToSpawn = 1;
	if (FMath::FRand() < HerdChance)
	{
		NumToSpawn = FMath::RandRange(HerdSizeRange.X, HerdSizeRange.Y);
	}

	for (int32 i = 0; i < NumToSpawn; ++i)
	{
		if (GameMode->GetNumEnemiesAlive() >= MaxConcurrentEnemies)
			break;

		TSubclassOf<ABaseCharacter> EnemyClass = PickEnemyClass(t);
		if (!EnemyClass) continue;

		AEnemySpawnPoint* Point =
			SpawnPoints[FMath::RandRange(0, SpawnPoints.Num() - 1)];
		if (!Point) continue;

		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride =
			ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		ABaseCharacter* Enemy = GetWorld()->SpawnActor<ABaseCharacter>(
			EnemyClass, Point->GetActorLocation(),
			FQuat::Identity.Rotator(), Params);

		if (!Enemy) continue;

		ApplyScaling(Enemy, t);
		GameMode->AddEnemy(Enemy);
	}

	// -------- shorten spawn interval as match progresses
	float NewInterval = FMath::Lerp(MinSpawnInterval, InitialSpawnInterval, t);
	GetWorldTimerManager().SetTimer(SpawnTimer, this, &AEnemySpawnManager::SpawnEnemy, NewInterval, true);
}

TSubclassOf<ABaseCharacter> AEnemySpawnManager::PickEnemyClass(float t) const
{
	const TArray<TSubclassOf<ABaseCharacter>>* Pool = &WeakEnemies;
	if (t < 0.66f && t >= 0.33f) Pool = &MediumEnemies;
	else if (t < 0.33f)          Pool = &StrongEnemies;

	if (Pool->IsEmpty()) return nullptr;

	//---log stuff
	const TCHAR* PoolName =
		(Pool == &WeakEnemies) ? TEXT("Weak") :
		(Pool == &MediumEnemies) ? TEXT("Medium") :
		(Pool == &StrongEnemies) ? TEXT("Strong") : TEXT("None");

	UE_LOG(LogTemp, Log, TEXT("[SpawnMgr] Using %s pool"), PoolName);


	return (*Pool)[FMath::RandRange(0, Pool->Num() - 1)];
}

void AEnemySpawnManager::ApplyScaling(ABaseCharacter* Enemy, float t) const
{
	UStatComponent* Stats = Enemy->FindComponentByClass<UStatComponent>();
	if (!Stats) return;

	float Mult = DifficultyCurve ? DifficultyCurve->GetFloatValue(1.f - t): 1.f + (1.f - t);

	// ----------  LOG BEFORE  ----------
	UE_LOG(LogTemp, Log, TEXT("[SpawnMgr] %s  scale x%.2f  HP before %.0f"),
		*Enemy->GetName(), Mult, Stats->MaxHealth);

	Stats->ScaleStats(Mult);

	// ----------  LOG AFTER  ----------
	UE_LOG(LogTemp, Log, TEXT("            -> HP now   %.0f"), Stats->MaxHealth);
}

void AEnemySpawnManager::CountdownStart()
{
	if (!CountdownTimer)
	{
		if (ABasePlayer* Player = Cast<ABasePlayer>(UGameplayStatics::GetPlayerPawn(this, 0)))
		{
			if (UPlayerHUD* HUD = Player->GetHUD())
			{
				CountdownTimer = Cast<UCountdownTimer>(HUD->GetWidgetFromName(TEXT("BossTimer")));
				if (CountdownTimer)
				{
					InitialHUDTime = CountdownTimer->GetCurrentTime();
				}
			}
		}
	}
	if (CountdownTimer && CountdownTimer->IsActive())
	{
		GetWorldTimerManager().ClearTimer(StartTimer);
		GetWorldTimerManager().SetTimer(SpawnTimer, this, &AEnemySpawnManager::SpawnEnemy, InitialSpawnInterval, true); 
	}
}

void AEnemySpawnManager::DisableSpawning()
{
	GetWorldTimerManager().ClearTimer(SpawnTimer);
}

