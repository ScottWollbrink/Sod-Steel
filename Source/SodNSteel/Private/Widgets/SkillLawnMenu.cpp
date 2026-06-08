// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/SkillLawnMenu.h"
#include "Widgets/ButtonWithText.h"
#include "Utility/SNSGameInstance.h"
#include "Components/TextBlock.h"

void USkillLawnMenu::SetCurrency(int NewValue)
{
	CurrencyText->SetText(FText::FromString(FString::FromInt(NewValue)));
}

void USkillLawnMenu::NativeConstruct()
{

	StartGameButton->OnClickedEvent.AddDynamic(this, &USkillLawnMenu::CloseSkillLawn);

	if (USNSGameInstance* GameInstance = Cast<USNSGameInstance>(GetGameInstance()))
	{
		StartGameButton->OnClickedEvent.AddDynamic(GameInstance, &USNSGameInstance::UnpauseGame);
	}
	if (BackgroundMusic && GetWorld())
	{
		MusicComponent = NewObject<UAudioComponent>(this);
		MusicComponent->bAutoActivate = false;
		MusicComponent->bIsUISound = true;
		MusicComponent->SetSound(BackgroundMusic);
		MusicComponent->RegisterComponentWithWorld(GetWorld());
		MusicComponent->Play();
	}
}

void USkillLawnMenu::CloseSkillLawn()
{
	if (MusicComponent && MusicComponent->IsPlaying()) 
	{
		MusicComponent->Stop(); 
	}
	this->RemoveFromParent();
}
