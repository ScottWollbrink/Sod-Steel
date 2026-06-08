// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/SNSGameMode.h"
#include "Actors/BasePlayer.h"
#include "Kismet/GameplayStatics.h"
#include "Actors/EnemySpawnManager.h"
#include "Actors/BasePlayerController.h"
#include "Widgets/ResultsWidget.h"
#include "Widgets/PlayerHUD.h"
#include "Widgets/CountdownTimer.h"
#include "EngineUtils.h"
#include "Utility/SNSGameInstance.h"


ASNSGameMode::ASNSGameMode() : NumberOfEnemies(0)
{
}

void ASNSGameMode::StartPlay()
{
	Super::StartPlay();
	BaseCharacterClass = ABaseCharacter::StaticClass();

	if (USNSGameInstance* GI = Cast<USNSGameInstance>(GetGameInstance()))
	{
		GameInstance = GI;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("GameInstance is invalid!"));
	}

	for (TActorIterator<AActor> iter(GetWorld(), BaseCharacterClass); iter; ++iter)
	{
		if (ABasePlayer* Player = Cast<ABasePlayer>(*iter))
		{
			//is player
			CurrentPlayer = Player;
			Player->OnPlayerLost.AddDynamic(this, &ASNSGameMode::RemovePlayer);
			//UE_LOG(LogTemp, Warning, TEXT("Player Found!"));
		}
		else
		{
			//is enemy
			AddEnemy(*iter);
			//UE_LOG(LogTemp, Warning, TEXT("Added Enemy!"));
		}


	}


	APlayerController* PlayerController = nullptr;
	for (TActorIterator<APlayerController> iter(GetWorld(), PlayerControllerClass); iter; ++iter)
	{
		PlayerController = *iter;
		break;
		//UE_LOG(LogTemp, Warning, TEXT("PlayerController found!"));
	}

	if (PlayerController != nullptr)
	{
		ResultsWidgetObject = CreateWidget<UResultsWidget>(PlayerController, ResultsWidgetClass);
		//UE_LOG(LogTemp, Warning, TEXT("Created widget!"));
	}
	//UE_LOG(LogTemp, Warning, TEXT("GameMode set up!"));

	TimeRemaining = LevelDuration;
	GetWorldTimerManager().SetTimer(LevelTimerHandle, this, &ASNSGameMode::AdvanceClock, 1.f, true);
	if (CurrentPlayer)
	{
		if (UPlayerHUD* HUD = CurrentPlayer->GetHUD())
		{
			// The CountdownTimer is a named widget in the HUD.  If yours is named
			// differently in UMG, change the text below accordingly.
			if (UCountdownTimer* Timer =
				Cast<UCountdownTimer>(HUD->GetWidgetFromName(TEXT("CountdownTimer"))))
			{
				Timer->OnCountdownExpired.AddDynamic(
					this, &ASNSGameMode::HandleCountdownExpired);
			}
			else
			{
				UE_LOG(LogTemp, Warning,
					TEXT("SNSGameMode: CountdownTimer widget not found in HUD"));
			}
		}
	}

	for (TActorIterator<AEnemySpawnManager> It(GetWorld()); It; ++It)
	{
		EnemySpawnManager = *It;
		break;                        
	}
	if (!EnemySpawnManager)
	{
		UE_LOG(LogTemp, Warning, TEXT("[GM] No EnemySpawnManager found!"));
	}
	AchievementSubsystem = GetGameInstance()->GetSubsystem<UAchievementSubsystem>();
	if (!AchievementSubsystem)
	{
		UE_LOG(LogTemp, Warning, TEXT("Achievement Subsystem not found!"));
	}
	else
	{
		
		AchievementSubsystem->ResetGrassTouchTracking();
		AchievementSubsystem->ResetAbilityTracking();
		AchievementSubsystem->StartLevelDamageTracking();
	}
	bHasCheckedGrassAchievements = false;
	
	EnemiesDefeatedThisRun = 0;
	if (AchievementSubsystem)
	{
		AchievementSubsystem->ResetEnemyDefeatCount();
	}
}


void ASNSGameMode::RemoveEnemy(AActor* DestroyedActor)
{
	NumberOfEnemies--;
	EnemiesDefeatedThisRun++;
	if (AchievementSubsystem)
	{
		AchievementSubsystem->IncrementEnemyDefeatCount();
	}

	if (NumberOfEnemies > 0)
	{
		// Did not win
	}
	else
	{
		// Win!!
		if (BossSpawned && AchievementSubsystem)
		{
			AchievementSubsystem->CheckSurvivalistAchievement(true);
		}

		if (AchievementSubsystem && !bHasCheckedGrassAchievements)
		{
			bHasCheckedGrassAchievements = true;
			AchievementSubsystem->CheckNoGrassTouchedAchievement();
		}

		if (ABasePlayer* Player = Cast<ABasePlayer>(UGameplayStatics::GetPlayerPawn(this, 0)))
		{
			Player->CheckNoSwordAchievement();
			Player->CheckNoMovementAchievement();
		}

		
		if (AchievementSubsystem)
		{
			AchievementSubsystem->CheckNoAbilityAchievement();
			AchievementSubsystem->EndLevelWithoutDamage();
		}

		ResultsWidgetObject->AddToViewport();
		ResultsWidgetObject->SetWin();
		GameInstance->PauseGame();
	}
}
void ASNSGameMode::AddEnemy(AActor* EnemyActor)
{
	EnemyActor->OnDestroyed.AddDynamic(this, &ASNSGameMode::RemoveEnemy);
	NumberOfEnemies++;
	//UE_LOG(LogTemp, Warning, TEXT(""));
}

void ASNSGameMode::RemovePlayer()
{

	if (AchievementSubsystem)
	{
		AchievementSubsystem->ResetEnemyDefeatCount();
	}

	ResultsWidgetObject->AddToViewport();
	FInputModeUIOnly InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways);
	InputMode.SetWidgetToFocus(ResultsWidgetObject->TakeWidget());
	ResultsWidgetObject->GetOwningPlayer()->SetInputMode(InputMode);
	GameInstance->PauseGame();
	//UE_LOG(LogTemp, Warning, TEXT("Player Lost!"));
}

void ASNSGameMode::AdvanceClock()
{
	TimeRemaining = FMath::Max(TimeRemaining - 1.f, 0.f);

	// need to broadcast to countdown adn current HUD at some poitn 
	//if (CurrentPlayer && CurrentPlayer->OnCountdownTick.IsBound())
	//	CurrentPlayer->OnCountdownTick.Broadcast(TimeRemaining);

	if (TimeRemaining <= 0.f && !BossSpawned)
	{
		BossSpawned = true;
		if (EnemySpawnManager) EnemySpawnManager->DisableSpawning();

		if (EnemySpawnManager)
		{
			if (TSubclassOf<AActor> BossBP = EnemySpawnManager->GetBossClass())
			{
				AddEnemy(GetWorld()->SpawnActor<AActor>(BossBP, FVector::ZeroVector, FRotator::ZeroRotator));
			}
		}
	}
}

void ASNSGameMode::HandleCountdownExpired()
{
	if (BossSpawned) return;   // safety

	BossSpawned = true;
	if (EnemySpawnManager) EnemySpawnManager->DisableSpawning();

	if (EnemySpawnManager)
	{
		if (TSubclassOf<AActor> BossBP = EnemySpawnManager->GetBossClass())
		{
			GetWorld()->SpawnActor<AActor>(BossBP, FVector::ZeroVector, FRotator::ZeroRotator);
		}
	}
}
