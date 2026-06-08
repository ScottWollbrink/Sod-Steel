// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MenuPlayerController.generated.h"

class USNSCheatManager;
/**
 * 
 */
UCLASS()
class SODNSTEEL_API AMenuPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UUserWidget> MenuClass;

	AMenuPlayerController();
	void BeginPlay() override;
private:
	UPROPERTY()  USNSCheatManager* SNSCheats;
protected:
	UPROPERTY()
	class UMainMenu* MainMenu;
};
