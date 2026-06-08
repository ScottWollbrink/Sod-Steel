// Fill out your copyright notice in the Description page of Project Settings.
 #pragma once
#include "CoreMinimal.h"
#include "Actors/BaseCharacter.h"
#include "Components/TextRenderComponent.h"
#include "Widgets/SkillLawnMenu.h" 
#include "Sound/SoundBase.h"
#include "Components/AudioComponent.h"
#include "BasePlayer.generated.h"

class AGridMap; 
class ABirdCompanion;
class ABaseWeapon; 
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerDeath);
/**
 * 
 */


UCLASS()
class SODNSTEEL_API ABasePlayer : public ABaseCharacter
{
	GENERATED_BODY()
	
	ABasePlayer();
public:
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = Deligate)
	FOnPlayerDeath OnPlayerLost;

	virtual void Tick(float DeltaTime) override;
	UTextRenderComponent* GodModeLabel;

	UPROPERTY(BlueprintReadOnly, Category = "Cheats")
	bool bGodModeActive = false;
	bool HealingHappening = false;
	bool hasgrassgrown = false;
	bool IsHealing(); 
	void SetHealing(bool HealState);

	UPROPERTY(EditAnywhere, Category = "GrassBomb")
	TSubclassOf<AGridMap> BombClass;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GrassBomb") 
	AGridMap* BombGrid; 

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GrassGridLevel")
	AGridMap* GrassGrid;

	UFUNCTION(BlueprintCallable, Category = "UI")
	class UPlayerHUD* GetHUD() const { return HUDObject; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* DashSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* DamageSound;

	void CheckNoSwordAchievement();
	void CheckNoMovementAchievement();
	void FailNoSwordAchievement();
	void FailNoMovementAchievement();


	void EquipWeapon(FName WeaponKey);

	void ToggleSkillLawn();

	void SaveWeapon(FName weapon);
	void LoadWeapon();

protected:
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapons")
	TMap<FName, TSubclassOf<ABaseWeapon>> WeaponMap;

	UPROPERTY(EditAnywhere, Category = "Companion") 
	TSubclassOf<ABirdCompanion> BirdClass; 

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Variables|Components");
	class USpringArmComponent* SpringArm;
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Variables|Components");
	class UCameraComponent* Camera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Variables|Components");
	float SpringArmLength;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Variables|Components");
	FRotator SpringArmRotation;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Variables|Player|Movement")
	float DashSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Variables|Player|Movement")
	float DashCooldownTime;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Variables|Player|Movement")
	float DashInvincibilityDuration = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	float LookDeadzone = 0.1f;

	FTimerHandle DashInvincibilityTimerHandle;

	
	void EnableDashInvincibility();
	void DisableDashInvincibility();


	TEnumAsByte<ECollisionResponse> OriginalPawnResponse;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Variables|Player|Rotation");
	float RotationInterpSpeed;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Variables|Player|HUD")
	TSubclassOf<UUserWidget> HUDClass;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Variables|Player|PauseMenu")
	TSubclassOf<UUserWidget> PauseMenuClass;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void HandleDeathStart(float NewValue, float MaxValue);
	

	// --- Skill Lawn ---
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Variables|Player|Skill")
	TSubclassOf<UUserWidget> SkillLawnClass;

	UUserWidget* SkillLawnWidget = nullptr;



	


	//Temp to be added to stats
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapons")
	FName WeaponToUse;

private:
	void InputAxisMoveForward(float AxisValue);
	void InputAxisStrafe(float AxisValue);
	void HandleLookRight(float Value);
	void HandleLookUp(float Value);
	void HandleMouseUsed(float Value);
	void UpdateLookRotation();
	void Dash();
	void GrassGrow();
	void BirdSpawn();
	bool CanDash();
	void DashCooldownFinished();
	void Attack();
	void Pause();
	void OpenSkillMenuToStartGame();
	UFUNCTION()
	void PlayerLost();

	UFUNCTION()
	void CallMagicAttackAnimation();
	UFUNCTION()
	void GrassBombSpawn();


	//Cheats---------------------------------
	UFUNCTION() void Cheat_ToggleGodKey();   
	UFUNCTION() void Cheat_RefillHealthKey();
	UFUNCTION() void Cheat_ToggleFPSKey();
	UFUNCTION() void Cheat_AddCurrency();
	UFUNCTION() void Cheat_EquipBaseWeapon();
	UFUNCTION() void Cheat_EquipGrassCaliber();


	UPROPERTY()
	USkillLawnMenu* SkillLawnMenu = nullptr;


	bool isDashing;
	bool mouseUsed;
	bool birdspawned = false;

	FVector2D LookInput;

	class UPlayerHUD* HUDObject;

	class UPauseMenu* PauseMenuObject;
	class APlayerController* PlayerController;
	class USNSGameInstance* GameInstance;

	bool bHasSwungSword = false;
	bool bHasMoved = false;

	bool bHasUsedConsoleCommand = false;
	void TrackConsoleCommandUsage();

};
