// Fill out your copyright notice in the Description page of Project Settings.

#include "Utility/SNSCheatManager.h"
#include "Actors/BasePlayer.h"
#include "Actors/StatComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/Engine.h"
#include "Widgets/PlayerHUD.h"

void USNSCheatManager::ToggleGod() //control + 1
{
    ABasePlayer* Player = Cast<ABasePlayer>(GetOuterAPlayerController()->GetPawn());
    if (!Player) { return; }

    bGodMode = !bGodMode;
    Player->bGodModeActive = bGodMode;
    Player->SetCanBeDamaged(!bGodMode);

    if (Player->GodModeLabel)
    {
        Player->GodModeLabel->SetHiddenInGame(!bGodMode);
    }

    const FString Msg = bGodMode ? TEXT("GOD MODE ENABLED") : TEXT("God mode disabled");
    GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, Msg);
}

void USNSCheatManager::RefillHealth() //control + 2
{
    ABasePlayer* Player = Cast<ABasePlayer>(GetOuterAPlayerController()->GetPawn());
    if (!Player) { return; }

    if (UStatComponent* Stats = Player->FindComponentByClass<UStatComponent>())
    {
        Stats->CurrentHealth = Stats->MaxHealth;
        Stats->BroadcastHealth();
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green,
            TEXT("Health refilled"));
    }
}

void USNSCheatManager::ToggleFPS()
{
    ABasePlayer* Player = Cast<ABasePlayer>(GetOuterAPlayerController()->GetPawn()); //Get player
    if (!Player)
    {
        return;
    }
    UPlayerHUD* PlayerHUD = Player->GetHUD(); //Get HUD
    bShowFPS = !bShowFPS;
    if (bShowFPS)
    {
        PlayerHUD->SetFPSTextVisibility(ESlateVisibility::Visible);
    }
    else
    {
        PlayerHUD->SetFPSTextVisibility(ESlateVisibility::Hidden);
    }
}

void USNSCheatManager::AddCurrency()
{
    ABasePlayer* Player = Cast<ABasePlayer>(GetOuterAPlayerController()->GetPawn()); //Get player
    if (!Player)
    {
        return;
    }
    Player->GetStatComponent()->AddCurrency(CurrencyToAdd);
}

void USNSCheatManager::EquipDefaultWeapon()
{
    ABasePlayer* Player = Cast<ABasePlayer>(GetOuterAPlayerController()->GetPawn()); //Get player
    if (!Player)
    {
        return;
    }
   // Player->EquipWeapon("BaseWeapon");
}

void USNSCheatManager::EquipGlowingMeleeWeapon()
{
    ABasePlayer* Player = Cast<ABasePlayer>(GetOuterAPlayerController()->GetPawn()); //Get player
    if (!Player)
    {
        return;
    }
   // Player->EquipWeapon("GrassCaliber");
}


