#include "Widgets/SkillLawnComponent.h"
#include "Actors/StatComponent.h"
#include "Actors/BasePlayer.h"
#include "Actors/SNSSaveGame.h"
#include "Kismet/GameplayStatics.h"

USkillLawnComponent::USkillLawnComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void USkillLawnComponent::BeginPlay()
{
    Super::BeginPlay();
    StatComp = GetOwner()->FindComponentByClass<UStatComponent>();
    LoadSkillLawnComponent();
}

void USkillLawnComponent::SaveSkillLawnComponent()
{
    const FString SlotName = TEXT("SkillLawnSave");
    const int32 UserIndex = 0;
    USNSSaveGame* SaveGameInstance = Cast<USNSSaveGame>(UGameplayStatics::CreateSaveGameObject(USNSSaveGame::StaticClass()));
    if (SaveGameInstance)
    {
        SaveGameInstance->SavedLevels = Levels;
        UGameplayStatics::SaveGameToSlot(SaveGameInstance, SlotName, UserIndex);

        UE_LOG(LogTemp, Log, TEXT("Skill Lawn saved"));
    }
}

void USkillLawnComponent::LoadSkillLawnComponent()
{
    const FString SlotName = TEXT("SkillLawnSave");
    const int32 UserIndex = 0;

    if (!UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex))
    {
        UE_LOG(LogTemp, Warning, TEXT("No save file found for Skill Lawn."));
        return;
    }

    USNSSaveGame* SaveGameInstance = Cast<USNSSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
    if (!SaveGameInstance)
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to load save game from slot."));
        return;
    }

    Levels = SaveGameInstance->SavedLevels;
}

int32 USkillLawnComponent::GetLevel(USkillNode* N) const
{
    if (!N) return 0;                   
    const int32* Lv = Levels.Find(N->Id);
    return Lv ? *Lv : 0;
}
bool USkillLawnComponent::IsMaxed(USkillNode* N) const { return GetLevel(N) >= N->MaxLevel; }

bool USkillLawnComponent::HasAnyPoints(USkillNode* N) const
{
    return GetLevel(N) > 0;
}

bool USkillLawnComponent::CanSee(USkillNode* N) const
{
    if (IsMaxed(N))        return true;
    if (N->Parents.Num() == 0) return true;          // root nodes are visible

    for (USkillNode* P : N->Parents)
        if (HasAnyPoints(P))                         // parent owns greater than or equalto 1 point
            return true;

    return false;                                    // still locked
}

bool USkillLawnComponent::CanUnlock(USkillNode* N) const
{
    if (!StatComp)                                      
        return false;

    int32 Lv = GetLevel(N);     
    if (N->bIsWeapon && Lv > 0)
        return true;

    if (Lv >= N->MaxLevel)                                   
        return false;

    // need at least one point in every parent before we can touch a child
    for (USkillNode* P : N->Parents)
        if (!HasAnyPoints(P))
            return false;

    if (N->bIsWeapon)                                      
    {
        const bool EnoughKills = StatComp->GetLifetimeKills() >= N->KillRequirement;
        const bool EnoughMoney = StatComp->HasEnoughCurrency(N->GetCostForLevel(Lv));
        return EnoughKills && EnoughMoney;                    
    }

    return StatComp->HasEnoughCurrency(N->GetCostForLevel(Lv));
}


bool USkillLawnComponent::TryUnlock(USkillNode* N)
{
    if (!CanUnlock(N)) return false;

    if (N->bIsWeapon && Levels.Contains(N->Id) && Levels[N->Id] > 0)
    {
        EquippedWeaponNode = N;

        if (ABasePlayer* P = Cast<ABasePlayer>(GetOwner())) {
            //P->EquipWeapon(N->WeaponKey);
            P->SaveWeapon(N->WeaponKey);
        }

        UE_LOG(LogTemp, Warning, TEXT("[Lawn] Re-equip %s"), *N->WeaponKey.ToString());
        OnWeaponEquipped.Broadcast(N->WeaponKey);

        return true;
    }


    int32  Lv = GetLevel(N);
    int32  Cost = N->GetCostForLevel(Lv);
    if (!StatComp->RemoveCurrency(Cost)) return false;

    Levels.FindOrAdd(N->Id) = Lv + 1;

    if (N->bIsWeapon)     
    {
        EquippedWeaponNode = N;

        if (ABasePlayer* P = Cast<ABasePlayer>(GetOwner())) {
           // P->EquipWeapon(N->WeaponKey);
            P->SaveWeapon(N->WeaponKey);
        }
        UE_LOG(LogTemp, Warning, TEXT("[Lawn] Bought & equipped %s"), *N->WeaponKey.ToString());
        OnWeaponEquipped.Broadcast(N->WeaponKey);
        OnNodeProgressed.Broadcast(N, Lv + 1);
    }
    else                   
    {
        if (N->LevelData.IsValidIndex(Lv)) {
            StatComp->ApplyModifiers(N->LevelData[Lv].Modifiers);
            StatComp->SaveStatComp();
        }


        OnNodeProgressed.Broadcast(N, Lv + 1);
    }

    SaveSkillLawnComponent();
    return true;
}
