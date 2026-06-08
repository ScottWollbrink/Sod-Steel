// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/BasePlayer.h"
#include "Actors/StatComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Widgets/PlayerHUD.h"
#include "Widgets/PauseMenu.h"
#include "../SodNSteel.h"
#include "Actors/BaseWeapon.h"
#include "Actors/GridMap.h"
#include "Actors/GridNode.h"
#include "Actors/BirdCompanion.h"
#include "Actors/BaseRangedWeapon.h"
#include "Actors/PlayerAnimInstance.h"
#include "Utility/SNSGameInstance.h"
#include "Actors/AchievementSubsystem.h"
#include "Widgets/CountdownTimer.h"
#include "Actors/MenuPlayerController.h"
#include "Components/TextRenderComponent.h"    
#include "GameFramework/PlayerController.h"   
#include "Widgets/SkillLawnMenu.h"
#include "Actors/SNSSaveGame.h"

ABasePlayer::ABasePlayer() :
	SpringArm(nullptr),
	Camera(nullptr),
	SpringArmLength(400),
	SpringArmRotation(FRotator(-120., 0., 0.)),
	DashSpeed(10.f),
	DashCooldownTime(3.f),
	RotationInterpSpeed(5.f),
	DashSound(nullptr),
	DamageSound(nullptr)
{
	PrimaryActorTick.bStartWithTickEnabled = true;

	bUseControllerRotationYaw = false;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->bInheritPitch = false;
	SpringArm->bInheritYaw = true;
	SpringArm->bInheritRoll = false;
	SpringArm->bDoCollisionTest = false;
	SpringArm->bEnableCameraLag = true;
	SpringArm->CameraLagSpeed = 10.0f;
	SpringArm->bUseCameraLagSubstepping = true;
	SpringArm->CameraLagMaxDistance = 300.f;


	Camera = CreateDefaultSubobject<UCameraComponent>("Camera");
	Camera->SetupAttachment(SpringArm);
	Camera->bUsePawnControlRotation = false;


	// GOD MODE STUFF------------------------
	GodModeLabel = CreateDefaultSubobject<UTextRenderComponent>(TEXT("GodModeLabel"));
	GodModeLabel->SetupAttachment(GetRootComponent());
	GodModeLabel->SetText(FText::FromString("GOD MODE"));
	GodModeLabel->SetHorizontalAlignment(EHTA_Center);
	GodModeLabel->SetWorldSize(50.f);
	GodModeLabel->SetHiddenInGame(true);
}

void ABasePlayer::BeginPlay()
{
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		PlayerController = PC;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerController is invalid!"));
	}

	if (USNSGameInstance* GI = Cast<USNSGameInstance>(GetGameInstance()))
	{
		GameInstance = GI;

		// Start tracking no damage achievements
		if (UAchievementSubsystem* AchievementSystem = GI->GetSubsystem<UAchievementSubsystem>())
		{
			AchievementSystem->StartNoDamageTracking();
			UE_LOG(LogTemp, Log, TEXT("No damage achievement tracking started"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("GameInstance is invalid!"));
	}

	HUDObject = CreateWidget<UPlayerHUD>(PlayerController, HUDClass);
	HUDObject->AddToViewport();
	StatComponent->OnHealthChanged.AddDynamic(HUDObject, &UPlayerHUD::SetHealth);
	StatComponent->OnStaminaChanged.AddDynamic(HUDObject, &UPlayerHUD::SetStamina);
	StatComponent->OnCurrencyChanged.AddDynamic(HUDObject, &UPlayerHUD::SetCurrency);
	UE_LOG(LogTemp, Warning, TEXT("StatComponent delegates bound"));

	Super::BeginPlay();

	LoadWeapon();

	//EquipWeapon(WeaponToUse);

	AnimationInstance->OnDeathEnded.AddDynamic(this, &ABasePlayer::PlayerLost);

	OpenSkillMenuToStartGame();

}


void ABasePlayer::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);


	SpringArm->TargetArmLength = SpringArmLength;
	SpringArm->SetRelativeRotation(SpringArmRotation);
	SpringArm->SetRelativeLocation(FVector(0.f, 0.f, 190.f));
}

void ABasePlayer::EquipWeapon(FName WeaponKey)
{
	UE_LOG(LogTemp, Warning, TEXT("EquipWeapon called with %s"), *WeaponKey.ToString());

	if (!WeaponMap.Contains(WeaponKey))
	{
		UE_LOG(LogTemp, Warning, TEXT("Weapon key not found: %s"), *WeaponKey.ToString());
		return;
	}

	TSubclassOf<ABaseWeapon> NewWeaponClass = WeaponMap[WeaponKey];

	if (!NewWeaponClass || !WeaponChildActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("EquipWeapon: Invalid weapon class or WeaponChildActor is null."));
		return;
	}

	if (NewWeaponClass)
	{
		ABaseWeapon* Defaults = NewWeaponClass->GetDefaultObject<ABaseWeapon>();
		UE_LOG(LogTemp, Warning, TEXT("Weapon Defaults for %s: Damage=%f"),
			*NewWeaponClass->GetName(),
			Defaults ? Defaults->Damage : -1.0f);
	}

	if (Weapon) {
		Weapon->Destroy();
		Weapon = nullptr;
	}


	WeaponChildActor->SetChildActorClass(NewWeaponClass);
	WeaponChildActor->CreateChildActor();

	AActor* NewChild = WeaponChildActor->GetChildActor();
	if (!NewChild) {
		UE_LOG(LogTemp, Error, TEXT("EquipWeaponByName: Failed to create child actor."));
		return;
	}

	NewChild->SetOwner(this);
	Weapon = Cast <ABaseWeapon>(NewChild);

	if (Weapon) {
		ABaseWeapon* CDO = Weapon->GetClass()->GetDefaultObject<ABaseWeapon>();
		Weapon->Damage = CDO->Damage;
	}

	if (!Weapon) {
		UE_LOG(LogTemp, Error, TEXT("EquipWeaponByName: Failed to cast new weapon."));
		return;
	}

	// TODO: add animation swapping check here 
	if (Weapon->IsA<ABaseRangedWeapon>()) {
		Weapon->OnAttack.AddDynamic(this, &ABasePlayer::CallMagicAttackAnimation);
	}
	else if (Weapon->IsA<ABaseWeapon>()) {
		Weapon->OnAttack.AddDynamic(this, &ABaseCharacter::CallAttackAnimation);
	}


	if (AnimationInstance) {
		AnimationInstance->OnSwingFollowThroughEnded.AddDynamic(Weapon, &ABaseWeapon::InitalSwingStopped);
		ABaseRangedWeapon* RangedWeapon = Cast<ABaseRangedWeapon>(Weapon);
		if (RangedWeapon) {
			AnimationInstance->OnFireRangedAttack.AddDynamic(RangedWeapon, &ABaseRangedWeapon::FireRangedAttack);
		}
	}
}

void ABasePlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (mouseUsed) {
		FHitResult result;
		PlayerController->GetHitResultUnderCursor(ECC_Visibility, false, result);

		if (result.bBlockingHit) {
			FVector FacingDirection = (result.ImpactPoint - GetActorLocation());
			FacingDirection.Z = 0;

			if (!FacingDirection.IsNearlyZero()) {
				FacingDirection.Normalize();
				FRotator PlayerRotation = FacingDirection.Rotation();
				FRotator InterpRotation = FMath::RInterpTo(GetActorRotation(), PlayerRotation, DeltaTime, RotationInterpSpeed);
				SetActorRotation(FRotator(0.0f, InterpRotation.Yaw, 0.0f));
			}
		}
	}

}

void ABasePlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (!GetController()->IsA<AMenuPlayerController>()) {
		PlayerInputComponent->BindAxis("MoveForward", this, &ABasePlayer::InputAxisMoveForward);
		PlayerInputComponent->BindAxis("Strafe", this, &ABasePlayer::InputAxisStrafe);

		PlayerInputComponent->BindAxis("LookRight", this, &ABasePlayer::HandleLookRight);
		PlayerInputComponent->BindAxis("LookUp", this, &ABasePlayer::HandleLookUp);

		//set up input to check if mouse used
		PlayerInputComponent->BindAxis("MouseUsed", this, &ABasePlayer::HandleMouseUsed);

		PlayerInputComponent->BindAction("Dash", IE_Pressed, this, &ABasePlayer::Dash);
		PlayerInputComponent->BindAction("Attack", IE_Pressed, this, &ABasePlayer::Attack);

		PlayerInputComponent->BindAction("GrassGrow", IE_Pressed, this, &ABasePlayer::GrassGrow);
		PlayerInputComponent->BindAction("BirdSpawn", IE_Pressed, this, &ABasePlayer::BirdSpawn);
		PlayerInputComponent->BindAction("GoldenGrass", IE_Pressed, this, &ABasePlayer::GrassBombSpawn); 

		PlayerInputComponent->BindAction("EquipBaseWeapon", IE_Pressed, this, &ABasePlayer::Cheat_EquipBaseWeapon);
		PlayerInputComponent->BindAction("EquipGrassCaliber", IE_Pressed, this, &ABasePlayer::Cheat_EquipGrassCaliber);

		//---------------------------------------------
		PlayerInputComponent->BindKey(EKeys::O, IE_Pressed, this, &ABasePlayer::ToggleSkillLawn);

		FInputActionBinding& PauseBinding = PlayerInputComponent->BindAction("Pause", IE_Pressed, this, &ABasePlayer::Pause);
		PauseBinding.bExecuteWhenPaused = true;
	}

	//CHEAT STUFF----------------------------------
	PlayerInputComponent->BindKey(EKeys::One, IE_Pressed, this, &ABasePlayer::Cheat_ToggleGodKey);
	PlayerInputComponent->BindKey(EKeys::Two, IE_Pressed, this, &ABasePlayer::Cheat_RefillHealthKey);
	FInputKeyBinding& FPSBinding = PlayerInputComponent->BindKey(EKeys::Three, IE_Pressed, this, &ABasePlayer::Cheat_ToggleFPSKey);
	FPSBinding.bExecuteWhenPaused = true;
	FInputKeyBinding& AddMoneyBinding = PlayerInputComponent->BindKey(EKeys::Four, IE_Pressed, this, &ABasePlayer::Cheat_AddCurrency);
	AddMoneyBinding.bExecuteWhenPaused = true;
}

void ABasePlayer::HandleDeathStart(float NewValue, float MaxValue)
{
	Super::HandleDeathStart(NewValue, MaxValue);
	this->DisableInput(PlayerController);
}

void ABasePlayer::InputAxisMoveForward(float AxisValue)
{

	if (FMath::Abs(AxisValue) > 0.01f && !bHasMoved)
	{
		bHasMoved = true;
		FailNoMovementAchievement();
	}

	AddMovementInput(FRotator(0., GetControlRotation().Yaw, 0.).Vector(), AxisValue);
}

void ABasePlayer::InputAxisStrafe(float AxisValue)
{

	if (FMath::Abs(AxisValue) > 0.01f && !bHasMoved)
	{
		bHasMoved = true;
		FailNoMovementAchievement();
	}

	AddMovementInput(FRotationMatrix(FRotator(0., GetControlRotation().Yaw, 0.)).GetScaledAxis(EAxis::Y), AxisValue);
}
void ABasePlayer::HandleLookRight(float Value)
{
	if (FMath::Abs(Value) > 0.0001f) {
		mouseUsed = false;
		LookInput.Y = Value;
		UpdateLookRotation();
	}
}

void ABasePlayer::HandleLookUp(float Value)
{
	if (FMath::Abs(Value) > 0.0001f) {
		mouseUsed = false;
		LookInput.X = Value;
		UpdateLookRotation();
	}
}

void ABasePlayer::HandleMouseUsed(float Value)
{
	if (FMath::Abs(Value) > 0.0001f)
		mouseUsed = true;
}

void ABasePlayer::UpdateLookRotation()
{
	if (LookInput.SizeSquared() > FMath::Square(LookDeadzone))
	{
		FVector LookDir = FVector(LookInput.X, LookInput.Y, 0.f);
		FRotator TargetRot = LookDir.Rotation();
		FRotator TargetYawOnly = FRotator(0.f, TargetRot.Yaw, 0.f);

		// Interpolate from current to target rotation
		FRotator InterpRotation = FMath::RInterpTo(
			GetActorRotation(),
			TargetYawOnly,
			GetWorld()->GetDeltaSeconds(),
			RotationInterpSpeed
		);

		SetActorRotation(InterpRotation);
	}
}

void ABasePlayer::Dash()
{
	constexpr float DashStaminaCost = 25.f; //for statmanager
	if (CanDash())
	{
		isDashing = true;
		EnableDashInvincibility();
		if (DashSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, DashSound, GetActorLocation(), 0.5f);
		}
		FTimerHandle DashCooldownHandle;
		GetWorld()->GetTimerManager().SetTimer(DashCooldownHandle, this, &ABasePlayer::DashCooldownFinished, DashCooldownTime, false);
		GetWorld()->GetTimerManager().SetTimer(DashInvincibilityTimerHandle, this, &ABasePlayer::DisableDashInvincibility, DashInvincibilityDuration, false);

		FVector LaunchVel = FVector(GetVelocity().X, GetVelocity().Y, 0.f);
		if (LaunchVel.SizeSquared() < 200.f)
		{
			LaunchVel = GetActorForwardVector() * 200.f;
		}
		LaunchVel *= DashSpeed;
		LaunchCharacter(LaunchVel, false, false);

		// Track ability usage for achievements
		if (GameInstance)
		{
			if (UAchievementSubsystem* AchievementSystem = GameInstance->GetSubsystem<UAchievementSubsystem>())
			{
				UE_LOG(LogTemp, Display, TEXT("[Player] Dash used - Tracking for achievement"));
				AchievementSystem->TrackAbilityUsed();
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("[Player] Dash used but AchievementSystem is null!"));
			}
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("[Player] Dash used but GameInstance is null!"));
		}
	}
}
void ABasePlayer::GrassGrow()
{
	if (hasgrassgrown)
	{
		return;
	}
	else
	{
		FVector Start = GetActorLocation();
		FVector End = Start - FVector(0.f, 0.f, 600.f);

		FHitResult HitResult;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);
		DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 2.0f, 0, 2.0f);
		bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_GameTraceChannel1, Params);

		if (bHit && HitResult.GetActor()->IsA<AGridNode>())
		{
			hasgrassgrown = true;
			AGridNode* GridNode = Cast<AGridNode>(HitResult.GetActor());
			GrassGrid = Cast<AGridMap>(GridNode->GetOwner());
			GrassGrid->bPlayerTriggeredSpread = true;
			int GridNodeX = GridNode->GetIndexX();
			int GridNodeY = GridNode->GetIndexY();
			GrassGrid->PlayerTriggeredNodeIndexX = GridNodeX;
			GrassGrid->PlayerTriggeredNodeIndexY = GridNodeY;
			UE_LOG(LogTemp, Warning, TEXT("Player triggered grid at (%d, %d)"), GridNode->GetIndexX(), GridNode->GetIndexY());
			if (HUDObject && HUDObject->PressG)
			{
				HUDObject->PressG->SetVisibility(ESlateVisibility::Hidden);
				UCountdownTimer* CountdownTimer = Cast<UCountdownTimer>(HUDObject->GetWidgetFromName(TEXT("BossTimer")));
				if (CountdownTimer)
				{
					CountdownTimer->SetbIsactive();
				}
				else
				{
					UE_LOG(LogTemp, Error, TEXT("CountdownTimer widget not found in HUD!"));
				}
			}

			GrassGrid->SpawnGrassBF();

			/*if (GrassSpawnSound)
			{
				UGameplayStatics::PlaySoundAtLocation(this, GrassSpawnSound, GetActorLocation());
			}*/

		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Line trace did not hit a valid GridNode"));
		}
	}

}
void ABasePlayer::BirdSpawn()
{
	if (!birdspawned) 
	{
		if (!BirdClass || !StatComponent) return;

		const int BirdCost = 5;

		if (StatComponent->GetCurrentCurrency() < BirdCost) 
		{
			UE_LOG(LogTemp, Warning, TEXT("Not enough currency to spawn bird. Required: %d"), BirdCost); 
			return;
		}

		StatComponent->RemoveCurrency(BirdCost);

		FVector SpawnLocation = GetActorLocation() + FVector(0.f, 0.f, 250.f);
		FRotator SpawnRotation = GetActorRotation();

		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = this;

		ABirdCompanion* Bird = GetWorld()->SpawnActor<ABirdCompanion>(BirdClass, SpawnLocation, SpawnRotation, SpawnParams);
		birdspawned = true;
	}

}
void ABasePlayer::EnableDashInvincibility()
{

	UCapsuleComponent* CapsuleComp = GetCapsuleComponent();
	if (CapsuleComp)
	{

		OriginalPawnResponse = CapsuleComp->GetCollisionResponseToChannel(ECC_Pawn);


		CapsuleComp->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);


	}
}

void ABasePlayer::DisableDashInvincibility()
{

	UCapsuleComponent* CapsuleComp = GetCapsuleComponent();
	if (CapsuleComp)
	{

		CapsuleComp->SetCollisionResponseToChannel(ECC_Pawn, OriginalPawnResponse);


	}
}

bool ABasePlayer::CanDash()
{
	return !isDashing;
}

void ABasePlayer::DashCooldownFinished()
{
	isDashing = false;
}

void ABasePlayer::Attack()
{

	if (!bHasSwungSword)
	{
		bHasSwungSword = true;
		FailNoSwordAchievement();
	}

	Weapon->Attack();
}

void ABasePlayer::Pause()
{
	if (!GameInstance->IsGamePaused)
	{
		PauseMenuObject = CreateWidget<UPauseMenu>(PlayerController, PauseMenuClass);
		PauseMenuObject->AddToViewport();
		GameInstance->PauseGame();
	}
	else
	{
		PauseMenuObject->RemoveFromViewport();
		PauseMenuObject->RemoveFromParent();
		GameInstance->UnpauseGame();
	}
}

void ABasePlayer::OpenSkillMenuToStartGame()
{
	GameInstance->PauseGame();
	ToggleSkillLawn();
}

void ABasePlayer::PlayerLost()
{
	OnPlayerLost.Broadcast();
}

void ABasePlayer::CallMagicAttackAnimation()
{
	AnimationInstance->MagicAttackAnimation();
}

void ABasePlayer::GrassBombSpawn()
{
	const int GrassCost = 5;

	if (StatComponent->GetCurrentCurrency() < GrassCost)
	{
		UE_LOG(LogTemp, Warning, TEXT("Not enough currency to spawn Grass. Required: %d"), GrassCost);
		return;
	}

	StatComponent->RemoveCurrency(GrassCost);
	if (BombClass)
	{
		FVector SpawnLocation = GetActorLocation() - FVector(0.f, 0.f, 74.f);
		BombGrid = GetWorld()->SpawnActor<AGridMap>(BombClass, SpawnLocation, FRotator::ZeroRotator);
		if (BombGrid)
		{
			BombGrid->SpawnGrid();
			BombGrid->SpawnGrassBF();
		}
	}
}

bool ABasePlayer::IsHealing()
{
	return HealingHappening;
}

void ABasePlayer::SetHealing(bool HealState)
{
	HealingHappening = HealState;
}


void ABasePlayer::CheckNoSwordAchievement()
{
	if (!bHasSwungSword)
	{
		if (USNSGameInstance* GI = Cast<USNSGameInstance>(GetGameInstance()))
		{
			if (UAchievementSubsystem* AchievementSystem = GI->GetSubsystem<UAchievementSubsystem>())
			{
				AchievementSystem->UnlockAchievement("ACHIEVEMENT_NO_SWORD");
				UE_LOG(LogTemp, Warning, TEXT("Achievement Unlocked: Pacifist - Won without swinging the sword"));
			}
		}
	}
}

void ABasePlayer::CheckNoMovementAchievement()
{
	if (!bHasMoved)
	{
		if (USNSGameInstance* GI = Cast<USNSGameInstance>(GetGameInstance()))
		{
			if (UAchievementSubsystem* AchievementSystem = GI->GetSubsystem<UAchievementSubsystem>())
			{
				AchievementSystem->UnlockAchievement("ACHIEVEMENT_NO_MOVEMENT");
				UE_LOG(LogTemp, Warning, TEXT("Achievement Unlocked: Immovable Object - Won without moving"));
			}
		}
	}
}

void ABasePlayer::FailNoSwordAchievement()
{
	UE_LOG(LogTemp, Warning, TEXT("Achievement Failed: Pacifist - Player swung the sword"));
}

void ABasePlayer::FailNoMovementAchievement()
{
	UE_LOG(LogTemp, Warning, TEXT("Achievement Failed: Immovable Object - Player moved"));
}






void ABasePlayer::TrackConsoleCommandUsage()
{
	if (!bHasUsedConsoleCommand)
	{
		bHasUsedConsoleCommand = true;


		if (USNSGameInstance* GI = Cast<USNSGameInstance>(GetGameInstance()))
		{
			if (UAchievementSubsystem* AchievementSubsystem = GI->GetSubsystem<UAchievementSubsystem>())
			{
				AchievementSubsystem->TrackConsoleCommandUsed();
			}
		}
	}
}

void ABasePlayer::Cheat_ToggleGodKey()
{
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (PC->IsInputKeyDown(EKeys::LeftControl) || PC->IsInputKeyDown(EKeys::RightControl))
		{
			PC->ConsoleCommand(TEXT("ToggleGod"));
			TrackConsoleCommandUsage();
		}
	}
}

void ABasePlayer::Cheat_RefillHealthKey()
{
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (PC->IsInputKeyDown(EKeys::LeftControl) || PC->IsInputKeyDown(EKeys::RightControl))
		{
			PC->ConsoleCommand(TEXT("RefillHealth"));
			TrackConsoleCommandUsage();
		}
	}
}

void ABasePlayer::Cheat_ToggleFPSKey()
{
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (PC->IsInputKeyDown(EKeys::LeftControl) || PC->IsInputKeyDown(EKeys::RightControl))
		{
			PC->ConsoleCommand(TEXT("ToggleFPS"));
			TrackConsoleCommandUsage();
		}
	}
}

void ABasePlayer::Cheat_AddCurrency()
{
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (PC->IsInputKeyDown(EKeys::LeftControl) || PC->IsInputKeyDown(EKeys::RightControl))
		{
			PC->ConsoleCommand(TEXT("AddCurrency"));
			TrackConsoleCommandUsage();
		}
	}
}

void ABasePlayer::Cheat_EquipBaseWeapon()
{
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (PC)
		{
			PC->ConsoleCommand(TEXT("EquipDefaultWeapon"));
			TrackConsoleCommandUsage();
		}
	}
}

void ABasePlayer::Cheat_EquipGrassCaliber()
{
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (PC)
		{
			PC->ConsoleCommand(TEXT("EquipGlowingMeleeWeapon"));
			TrackConsoleCommandUsage();
		}
	}
}


void ABasePlayer::ToggleSkillLawn()
{
	if (!SkillLawnClass)
	{
		UE_LOG(LogTemp, Error, TEXT("SkillLawnClass not set on %s"), *GetName());
		return;
	}

	if (!PlayerController) PlayerController = Cast<APlayerController>(GetController());
	if (!PlayerController)
	{
		UE_LOG(LogTemp, Error, TEXT("No PlayerController yet – toggle skipped"));
		return;
	}

	/* ---------- already open?  ---------- */
	if (SkillLawnWidget && SkillLawnWidget->IsInViewport())
	{
		//-- Close -------------------------------------------------------------
		SkillLawnMenu = Cast<USkillLawnMenu>(SkillLawnWidget);
		if (SkillLawnMenu && StatComponent) {
			StatComponent->OnCurrencyChanged.RemoveDynamic(SkillLawnMenu, &USkillLawnMenu::SetCurrency);
		}
		SkillLawnWidget->RemoveFromParent();
		SkillLawnWidget = nullptr;

		PlayerController->SetInputMode(FInputModeGameOnly());
		PlayerController->bShowMouseCursor = false;
		return;
	}

	/* ---------- not open – create it ---- */
	SkillLawnWidget = CreateWidget<UUserWidget>(PlayerController, SkillLawnClass);
	if (!SkillLawnWidget)
	{
		UE_LOG(LogTemp, Error, TEXT("CreateWidget<SkillLawn> failed"));
		return;
	}

	SkillLawnWidget->AddToViewport(/*ZOrder=*/100);		// draw on top

	SkillLawnMenu = Cast<USkillLawnMenu>(SkillLawnWidget);
	if (SkillLawnMenu && StatComponent) {
		SkillLawnMenu->SetCurrency(StatComponent->GetCurrentCurrency());
		StatComponent->OnCurrencyChanged.AddDynamic(SkillLawnMenu, &USkillLawnMenu::SetCurrency);
	}
	// Keep game AND UI input so the ‘O’ key comes through again
	FInputModeGameAndUI Mode;
	Mode.SetWidgetToFocus(SkillLawnWidget->TakeWidget());     // initial keyboard focus
	Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	Mode.SetHideCursorDuringCapture(false);

	PlayerController->SetInputMode(Mode);
	PlayerController->bShowMouseCursor = true;
}


void ABasePlayer::SaveWeapon(FName weapon)
{
	const FString SlotName = TEXT("WeaponSave");
	const int32 UserIndex = 0;
	USNSSaveGame* SaveGameInstance = Cast<USNSSaveGame>(UGameplayStatics::CreateSaveGameObject(USNSSaveGame::StaticClass()));
	if (SaveGameInstance)
	{
		SaveGameInstance->SavedWeapon = weapon;
		UGameplayStatics::SaveGameToSlot(SaveGameInstance, SlotName, UserIndex);

		UE_LOG(LogTemp, Log, TEXT("Weapon saved"));
	}
}

void ABasePlayer::LoadWeapon()
{
	const FString SlotName = TEXT("WeaponSave");
	const int32 UserIndex = 0;

	if (!UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("No save file found for weapon."));
		return;
	}

	USNSSaveGame* SaveGameInstance = Cast<USNSSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
	if (!SaveGameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load save game from slot."));
		return;
	}

	WeaponToUse = SaveGameInstance->SavedWeapon;
}
