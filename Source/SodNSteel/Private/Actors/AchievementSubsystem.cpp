// Fill out your copyright notice in the Description page of Project Settings.
#include "Actors/AchievementSubsystem.h"
#include "Kismet/GameplayStatics.h"
//#include "Widgets/PopupAchievement.h"
#include "Widgets/AchivementWidget.h" 
#include "Actors/GrassActor.h"
#include "Actors/SNSSaveGame.h"

//------------------------------------------------------------------------------
// Initialization & Cleanup
//------------------------------------------------------------------------------

void UAchievementSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	TSubclassOf<UAchivementWidget> LoadedWidgetClass = StaticLoadClass(UUserWidget::StaticClass(), nullptr, TEXT("/Game/UI/Widgets/WBP_AchivementNotify.WBP_AchivementNotify_C"));
	if (LoadedWidgetClass)
	{
		AchievementNotificationWidgetClass = LoadedWidgetClass;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to load AchievementNotificationWidgetClass from path: /Game/UI/Widgets/WBP_AchivementNotify.WBP_AchivementNotify_C"));
	}

	EnemyDefeatCount = 0;
	GameStartTime = GetWorld()->GetTimeSeconds();
	bBossFightStarted = false;

	InitializeAchievements();
	LoadAchievements();
	StartNoDamageTracking();
	ResetAbilityTracking();
}

void UAchievementSubsystem::Deinitialize()
{
	SaveAchievements();
	Super::Deinitialize();
}

//------------------------------------------------------------------------------
// Achievement Core Functions
//------------------------------------------------------------------------------

void UAchievementSubsystem::UnlockAchievement(const FString& AchievementID)
{

	if (bIsDisplayingAchievement)
	{
		//This delays the achievement from being displayed if one is already showing
		FTimerHandle DelayHandle;
		GetWorld()->GetTimerManager().SetTimer(DelayHandle, [this, AchievementID]()
			{
				bIsDisplayingAchievement = false;
				UnlockAchievement(AchievementID);
			}, 4.0f, false);
		return;
	}

	if (!Achievements.Contains(AchievementID))
	{
		UE_LOG(LogTemp, Warning, TEXT("Achievement %s does not exist"), *AchievementID);
		return;
	}

	FAchievementData& Achievement = Achievements[AchievementID];
	if (!Achievement.bUnlocked)
	{
		Achievement.bUnlocked = true;
		Achievement.Progress = Achievement.ProgressRequired;
		OnAchievementUnlocked.Broadcast(Achievement);
		SaveAchievements();

		UE_LOG(LogTemp, Display, TEXT("Achievement Unlocked: %s"), *Achievement.Title);

		UWorld* World = GetWorld();
		if (World && AchievementNotificationWidgetClass)
		{
			UAchivementWidget* Widget = CreateWidget<UAchivementWidget>(World, AchievementNotificationWidgetClass);

			if (Widget)
			{
				bIsDisplayingAchievement = true; 
				Widget->AddToViewport();
				Widget->SetAchievementText(Achievement.Title + ": " + Achievement.Description);
				Widget->PlayShowAnimation();

				FTimerHandle ClearLockHandle; 
				GetWorld()->GetTimerManager().SetTimer(ClearLockHandle, [this]() 
					{
						bIsDisplayingAchievement = false; 
					}, 4.0f, false); 
			}

			if (AchievementID != "ACHIEVEMENT_HUNTER")
			{
				CheckAchievementHunter();
			}
		}
	}
}

void UAchievementSubsystem::UpdateAchievementProgress(const FString& AchievementID, float Progress)
{
	if (!Achievements.Contains(AchievementID))
	{
		UE_LOG(LogTemp, Warning, TEXT("Achievement %s does not exist"), *AchievementID);
		return;
	}

	FAchievementData& Achievement = Achievements[AchievementID];
	if (!Achievement.bUnlocked)
	{
		Achievement.Progress = FMath::Clamp(Progress, 0.0f, Achievement.ProgressRequired);
		OnAchievementProgressUpdated.Broadcast(Achievement, Achievement.Progress);

		if (Achievement.Progress >= Achievement.ProgressRequired)
		{
			UnlockAchievement(AchievementID);
		}
		else
		{
			SaveAchievements();
		}
	}
}

TArray<FAchievementData> UAchievementSubsystem::GetAllAchievements() const
{
	TArray<FAchievementData> AchievementArray;
	Achievements.GenerateValueArray(AchievementArray);
	return AchievementArray;
}

FAchievementData UAchievementSubsystem::GetAchievement(const FString& AchievementID) const
{
	if (Achievements.Contains(AchievementID))
	{
		return Achievements[AchievementID];
	}
	return FAchievementData();
}

bool UAchievementSubsystem::IsAchievementUnlocked(const FString& AchievementID) const
{
	if (Achievements.Contains(AchievementID))
	{
		return Achievements[AchievementID].bUnlocked;
	}
	return false;
}

//------------------------------------------------------------------------------
// Save/Load Functions
//------------------------------------------------------------------------------

void UAchievementSubsystem::SaveAchievements()
{
	USNSSaveGame* SaveGameInstance = Cast<USNSSaveGame>(UGameplayStatics::CreateSaveGameObject(USNSSaveGame::StaticClass()));
	if (SaveGameInstance)
	{
		TArray<FAchievementData> AchievementArray;
		Achievements.GenerateValueArray(AchievementArray);
		SaveGameInstance->SavedAchievements = AchievementArray;
		UGameplayStatics::SaveGameToSlot(SaveGameInstance, "AchievementsSave", 0);
	}
}

void UAchievementSubsystem::LoadAchievements()
{
	if (UGameplayStatics::DoesSaveGameExist("AchievementsSave", 0))
	{
		USNSSaveGame* SaveGameInstance = Cast<USNSSaveGame>(UGameplayStatics::LoadGameFromSlot("AchievementsSave", 0));
		if (SaveGameInstance)
		{
			for (const FAchievementData& SavedAchievement : SaveGameInstance->SavedAchievements)
			{
				if (Achievements.Contains(SavedAchievement.ID))
				{
					FAchievementData& Achievement = Achievements[SavedAchievement.ID];
					Achievement.bUnlocked = SavedAchievement.bUnlocked;
					Achievement.Progress = SavedAchievement.Progress;
				}
			}
		}
	}
}

//------------------------------------------------------------------------------
// Achievement Initialization
//------------------------------------------------------------------------------

void UAchievementSubsystem::InitializeAchievements()
{
	// No Damage Achievements
	{
		FAchievementData NoDamage10;
		NoDamage10.ID = "ACHIEVEMENT_NO_DAMAGE_10";
		NoDamage10.Title = "Untouchable Novice";
		NoDamage10.Description = "Don't take damage for 10 seconds";
		NoDamage10.ProgressRequired = 1.0f;
		Achievements.Add(NoDamage10.ID, NoDamage10);

		FAchievementData NoDamage30;
		NoDamage30.ID = "ACHIEVEMENT_NO_DAMAGE_30";
		NoDamage30.Title = "Untouchable Adept";
		NoDamage30.Description = "Don't take damage for 30 seconds";
		NoDamage30.ProgressRequired = 1.0f;
		Achievements.Add(NoDamage30.ID, NoDamage30);

		FAchievementData NoDamage60;
		NoDamage60.ID = "ACHIEVEMENT_NO_DAMAGE_60";
		NoDamage60.Title = "Untouchable Master";
		NoDamage60.Description = "Don't take damage for a minute";
		NoDamage60.ProgressRequired = 1.0f;
		Achievements.Add(NoDamage60.ID, NoDamage60);
	}

	// Skill Lawn Achievements
	{
		FAchievementData UpgradeEverything;
		UpgradeEverything.ID = "ACHIEVEMENT_UPGRADE_ALL";
		UpgradeEverything.Title = "Min Maxing";
		UpgradeEverything.Description = "Upgrade everything on the Skill Lawn";
		UpgradeEverything.ProgressRequired = 1.0f;
		Achievements.Add(UpgradeEverything.ID, UpgradeEverything);
	}

	// Grass Achievements
	{
		FAchievementData AllGrassActive;
		AllGrassActive.ID = "ACHIEVEMENT_ALL_GRASS_ACTIVE";
		AllGrassActive.Title = "Grass Master";
		AllGrassActive.Description = "All grass is active at the end of the level";
		AllGrassActive.ProgressRequired = 1.0f;
		Achievements.Add(AllGrassActive.ID, AllGrassActive);

		FAchievementData TouchGrass;
		TouchGrass.ID = "ACHIEVEMENT_TOUCH_GRASS";
		TouchGrass.Title = "Touching Grass";
		TouchGrass.Description = "Touch the grass for the first time";
		TouchGrass.ProgressRequired = 1.0f;
		Achievements.Add(TouchGrass.ID, TouchGrass);

		FAchievementData MoreYouGrow;
		MoreYouGrow.ID = "ACHIEVEMENT_MORE_YOU_GROW";
		MoreYouGrow.Title = "The More You Grow";
		MoreYouGrow.Description = "The grass fills in the whole level";
		MoreYouGrow.ProgressRequired = 1.0f;
		Achievements.Add(MoreYouGrow.ID, MoreYouGrow);

		FAchievementData ReapWhatYouSow;
		ReapWhatYouSow.ID = "ACHIEVEMENT_REAP_WHAT_YOU_SOW";
		ReapWhatYouSow.Title = "Reap What You Sow";
		ReapWhatYouSow.Description = "All grass is destroyed";
		ReapWhatYouSow.ProgressRequired = 1.0f;
		Achievements.Add(ReapWhatYouSow.ID, ReapWhatYouSow);

		FAchievementData BeatAroundTheBush;
		BeatAroundTheBush.ID = "ACHIEVEMENT_NO_GRASS_TOUCH";
		BeatAroundTheBush.Title = "Beat around the bush";
		BeatAroundTheBush.Description = "Beat a round without touching grass";
		BeatAroundTheBush.ProgressRequired = 1.0f;
		Achievements.Add(BeatAroundTheBush.ID, BeatAroundTheBush);
	}

	// Artifact Achievements
	{
		FAchievementData CollectAllArtifacts;
		CollectAllArtifacts.ID = "ACHIEVEMENT_COLLECT_ALL_ARTIFACTS";
		CollectAllArtifacts.Title = "Artifact Hunter";
		CollectAllArtifacts.Description = "Collect every Artifact at least once";
		CollectAllArtifacts.ProgressRequired = 1.0f;
		Achievements.Add(CollectAllArtifacts.ID, CollectAllArtifacts);
	}

	// Combat Achievements
	{
		FAchievementData Survivalist;
		Survivalist.ID = "ACHIEVEMENT_SURVIVALIST";
		Survivalist.Title = "Survivalist";
		Survivalist.Description = "Last 15 minutes and beat the boss";
		Survivalist.ProgressRequired = 1.0f;
		Achievements.Add(Survivalist.ID, Survivalist);

		FAchievementData LawnAndOrder;
		LawnAndOrder.ID = "ACHIEVEMENT_NO_DAMAGE_LEVEL";
		LawnAndOrder.Title = "Lawn and Order";
		LawnAndOrder.Description = "Beat a level without taking any damage";
		LawnAndOrder.ProgressRequired = 1.0f;
		Achievements.Add(LawnAndOrder.ID, LawnAndOrder);

		FAchievementData Defeat100;
		Defeat100.ID = "ACHIEVEMENT_DEFEAT_100";
		Defeat100.Title = "Centurion";
		Defeat100.Description = "Defeat 100 enemies in one run";
		Defeat100.ProgressRequired = 1.0f;
		Achievements.Add(Defeat100.ID, Defeat100);

		FAchievementData NoSword;
		NoSword.ID = "ACHIEVEMENT_NO_SWORD";
		NoSword.Title = "Paci-fist";
		NoSword.Description = "Win without swinging the sword";
		NoSword.ProgressRequired = 1.0f;
		Achievements.Add(NoSword.ID, NoSword);

		FAchievementData NoMovement;
		NoMovement.ID = "ACHIEVEMENT_NO_MOVEMENT";
		NoMovement.Title = "Immovable Object";
		NoMovement.Description = "Win the game without moving";
		NoMovement.ProgressRequired = 1.0f;
		Achievements.Add(NoMovement.ID, NoMovement);

		FAchievementData HealMaster;
		HealMaster.ID = "ACHIEVEMENT_HEAL_MASTER";
		HealMaster.Title = "I Need Healing";
		HealMaster.Description = "Heal over 1000 times in one round";
		HealMaster.ProgressRequired = 1000.0f;
		Achievements.Add(HealMaster.ID, HealMaster);

		// Ability Achievements
		{
			FAchievementData AbilityAddict;
			AbilityAddict.ID = "ACHIEVEMENT_ABILITY_ADDICT";
			AbilityAddict.Title = "Ability Addict";
			AbilityAddict.Description = "Use an ability 1000 times";
			AbilityAddict.ProgressRequired = 1000.0f;
			Achievements.Add(AbilityAddict.ID, AbilityAddict);

			FAchievementData NoAbility;
			NoAbility.ID = "ACHIEVEMENT_NO_ABILITY";
			NoAbility.Title = "Underpowered";
			NoAbility.Description = "Beat a round without using any abilities";
			NoAbility.ProgressRequired = 1.0f;
			Achievements.Add(NoAbility.ID, NoAbility);
		}
	}

	// Currency Achievements
	{
		FAchievementData FirstDollar;
		FirstDollar.ID = "ACHIEVEMENT_FIRST_DOLLAR";
		FirstDollar.Title = "Me First Dollar";
		FirstDollar.Description = "Collect money for the first time";
		FirstDollar.ProgressRequired = 1.0f;
		Achievements.Add(FirstDollar.ID, FirstDollar);

		FAchievementData MowMoney;
		MowMoney.ID = "ACHIEVEMENT_MOW_MONEY";
		MowMoney.Title = "Mow Money Mow Problems";
		MowMoney.Description = "Collect an absurd amount of money";
		MowMoney.ProgressRequired = 10000.0f; // Set this to desired "absurd" amount
		Achievements.Add(MowMoney.ID, MowMoney);
	}

	// Miscellaneous Achievements
	{
		FAchievementData ConsoleCommands;
		ConsoleCommands.ID = "ACHIEVEMENT_CONSOLE_COMMANDS";
		ConsoleCommands.Title = "You Cheater";
		ConsoleCommands.Description = "Discover console commands";
		ConsoleCommands.ProgressRequired = 1.0f;
		ConsoleCommands.bHidden = true; // This is a hidden achievement
		Achievements.Add(ConsoleCommands.ID, ConsoleCommands);
	}

	// Meta Achievement
	{
		FAchievementData AchievementHunter;
		AchievementHunter.ID = "ACHIEVEMENT_HUNTER";
		AchievementHunter.Title = "Achievement Hunter";
		AchievementHunter.Description = "Unlock all other achievements";
		AchievementHunter.ProgressRequired = 1.0f;
		Achievements.Add(AchievementHunter.ID, AchievementHunter);
	}
}

//------------------------------------------------------------------------------
// No Damage Tracking
//------------------------------------------------------------------------------
void UAchievementSubsystem::StartNoDamageTracking()
{
	bIsTrackingNoDamage = true;
	NoDamageTimer = 0.0f;

	// Reset the achievement flags for this session
	bHasUnlocked10SecondsThisSession = false;
	bHasUnlocked30SecondsThisSession = false;
	bHasUnlocked60SecondsThisSession = false;
}

void UAchievementSubsystem::PlayerTookDamage()
{
	if (bIsTrackingNoDamage)
	{
		NoDamageTimer = 0.0f;
		UE_LOG(LogTemp, Verbose, TEXT("Player took damage - No damage timer reset to 0"));
	}

	if (bLevelStarted)
	{
		bTookDamageThisLevel = true;
		UE_LOG(LogTemp, Display, TEXT("[Achievement] Player took damage during level - No longer eligible for Lawn and Order achievement"));
	}
}

void UAchievementSubsystem::UpdateNoDamageTimer(float DeltaTime)
{
	if (!bIsTrackingNoDamage)
		return;

	NoDamageTimer += DeltaTime;

	if (NoDamageTimer >= 10.0f && !IsAchievementUnlocked("ACHIEVEMENT_NO_DAMAGE_10"))
	{
		UnlockAchievement("ACHIEVEMENT_NO_DAMAGE_10");
	}

	if (NoDamageTimer >= 30.0f && !IsAchievementUnlocked("ACHIEVEMENT_NO_DAMAGE_30"))
	{
		UnlockAchievement("ACHIEVEMENT_NO_DAMAGE_30");
	}

	if (NoDamageTimer >= 60.0f && !IsAchievementUnlocked("ACHIEVEMENT_NO_DAMAGE_60"))
	{
		UnlockAchievement("ACHIEVEMENT_NO_DAMAGE_60");
	}
}

void UAchievementSubsystem::StartLevelDamageTracking()
{
	bLevelStarted = true;
	bTookDamageThisLevel = false;
	UE_LOG(LogTemp, Display, TEXT("[Achievement] Started tracking damage for Lawn and Order achievement"));
}

void UAchievementSubsystem::EndLevelWithoutDamage()
{
	if (!bLevelStarted)
		return;

	bLevelStarted = false;

	if (!bTookDamageThisLevel)
	{
		UE_LOG(LogTemp, Display, TEXT("[Achievement] Player completed level without taking damage - Unlocking Lawn and Order achievement"));
		UnlockAchievement("ACHIEVEMENT_NO_DAMAGE_LEVEL");
	}
	else
	{
		UE_LOG(LogTemp, Verbose, TEXT("[Achievement] Player took damage during level - Not eligible for Lawn and Order achievement"));
	}
}

//------------------------------------------------------------------------------
// Combat Tracking
//------------------------------------------------------------------------------

void UAchievementSubsystem::CheckSurvivalistAchievement(bool bDefeatedBoss)
{
	if (!bDefeatedBoss)
		return;

	// Check if player lasted at least 15 minutes (900 seconds)
	float CurrentTime = GetWorld()->GetTimeSeconds();
	float ElapsedTime = CurrentTime - GameStartTime;

	if (ElapsedTime >= 180.0f) // 15 minutes in seconds
	{
		// Player has survived 15 minutes and defeated the boss
		UnlockAchievement("ACHIEVEMENT_SURVIVALIST");
	}
}

void UAchievementSubsystem::IncrementEnemyDefeatCount()
{
	EnemyDefeatCount++;
	UE_LOG(LogTemp, Display, TEXT("[Achieve] Enemy defeated! Total count: %d/100 for Centurion achievement"), EnemyDefeatCount);

	// Update the progress for the Centurion achievement
	UpdateAchievementProgress("ACHIEVEMENT_DEFEAT_100", static_cast<float>(EnemyDefeatCount));
}

void UAchievementSubsystem::ResetEnemyDefeatCount()
{
	EnemyDefeatCount = 0;

	// Reset the progress for the Centurion achievement
	if (!IsAchievementUnlocked("ACHIEVEMENT_DEFEAT_100"))
	{
		UpdateAchievementProgress("ACHIEVEMENT_DEFEAT_100", 0.0f);
	}
}

//------------------------------------------------------------------------------
// Grass Tracking
//------------------------------------------------------------------------------

void UAchievementSubsystem::CheckNoGrassTouchedAchievement()
{
	if (bHasCheckedNoGrassAchievement)
		return;

	bHasCheckedNoGrassAchievement = true;

	TArray<AActor*> GrassActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AGrassActor::StaticClass(), GrassActors);

	bool bHasTouchedGrass = false;
	for (AActor* Actor : GrassActors)
	{
		AGrassActor* Grass = Cast<AGrassActor>(Actor);
		if (Grass && Grass->HasBeenTouchedThisRound())
		{
			bHasTouchedGrass = true;
			break;
		}
	}

	if (!bHasTouchedGrass && GrassActors.Num() > 0)
	{
		UnlockAchievement("ACHIEVEMENT_NO_GRASS_TOUCH");
	}
}

void UAchievementSubsystem::ResetGrassTouchTracking()
{
	bHasCheckedNoGrassAchievement = false;

	TArray<AActor*> GrassActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AGrassActor::StaticClass(), GrassActors);

	for (AActor* Actor : GrassActors)
	{
		AGrassActor* Grass = Cast<AGrassActor>(Actor);
		if (Grass)
		{
			Grass->ResetTouchTracking();
		}
	}
}

//------------------------------------------------------------------------------
// Currency Tracking
//------------------------------------------------------------------------------

void UAchievementSubsystem::TrackCurrencyCollected(int32 Amount)
{
	if (!IsAchievementUnlocked("ACHIEVEMENT_FIRST_DOLLAR"))
	{
		UnlockAchievement("ACHIEVEMENT_FIRST_DOLLAR");
	}

	if (!IsAchievementUnlocked("ACHIEVEMENT_MOW_MONEY"))
	{
		FAchievementData Achievement = GetAchievement("ACHIEVEMENT_MOW_MONEY");
		float NewProgress = Achievement.Progress + Amount;

		UpdateAchievementProgress("ACHIEVEMENT_MOW_MONEY", NewProgress);
	}
}

//------------------------------------------------------------------------------
// Ability Tracking
//------------------------------------------------------------------------------

void UAchievementSubsystem::TrackAbilityUsed()
{
	bHasUsedAbility = true;
	AbilityUseCount++;

	UE_LOG(LogTemp, Display, TEXT("[Achievement] Ability used! Total count: %d/1000 for Ability Addict achievement"), AbilityUseCount);

	if (!IsAchievementUnlocked("ACHIEVEMENT_ABILITY_ADDICT"))
	{
		UpdateAchievementProgress("ACHIEVEMENT_ABILITY_ADDICT", static_cast<float>(AbilityUseCount));

		if (AbilityUseCount % 100 == 0 || AbilityUseCount >= 990)
		{
			UE_LOG(LogTemp, Warning, TEXT("[Achievement] Progress: %d/1000 abilities used for Ability Addict achievement"), AbilityUseCount);
		}
	}
}

void UAchievementSubsystem::FailNoAbilityAchievement()
{
	bHasUsedAbility = true;
	UE_LOG(LogTemp, Display, TEXT("[Achievement] Ability used - No longer eligible for Underpowered achievement this round"));
}

void UAchievementSubsystem::CheckNoAbilityAchievement()
{
	UE_LOG(LogTemp, Display, TEXT("[Achievement] Checking Underpowered achievement - Has used ability: %s"),
		bHasUsedAbility ? TEXT("Yes") : TEXT("No"));

	if (!bHasUsedAbility)
	{
		UE_LOG(LogTemp, Warning, TEXT("[Achievement] Unlocking Underpowered achievement - Completed round without using abilities!"));
		UnlockAchievement("ACHIEVEMENT_NO_ABILITY");
	}
}

void UAchievementSubsystem::ResetAbilityTracking()
{
	bHasUsedAbility = false;
	UE_LOG(LogTemp, Display, TEXT("[Achievement] Reset ability tracking for new round"));
}

//------------------------------------------------------------------------------
// Miscellaneous
//------------------------------------------------------------------------------

void UAchievementSubsystem::TrackConsoleCommandUsed()
{
	UnlockAchievement("ACHIEVEMENT_CONSOLE_COMMANDS");
}

void UAchievementSubsystem::CheckAchievementHunter()
{
	if (IsAchievementUnlocked("ACHIEVEMENT_HUNTER"))
	{
		return;
	}

	bool bAllOthersUnlocked = true;
	for (const auto& Pair : Achievements)
	{
		const FString& AchievementID = Pair.Key;
		const FAchievementData& Achievement = Pair.Value;

		if (AchievementID == "ACHIEVEMENT_HUNTER")
		{
			continue;
		}

		if (!Achievement.bUnlocked)
		{
			bAllOthersUnlocked = false;
			break;
		}
	}

	if (bAllOthersUnlocked)
	{
		UnlockAchievement("ACHIEVEMENT_HUNTER");
		UE_LOG(LogTemp, Display, TEXT("All achievements unlocked! Achievement Hunter achievement unlocked."));
	}
}
