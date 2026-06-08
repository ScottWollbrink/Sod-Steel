#include "Actors/Pickup.h"
#include "Components/SphereComponent.h"
#include "Actors/StatComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Actors/BasePlayer.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "Actors/BaseWeapon.h"

APickup::APickup()
{
    PrimaryActorTick.bCanEverTick = true;

    CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
    RootComponent = CollisionSphere;
    CollisionSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

    PickupMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupMesh"));
    PickupMesh->SetupAttachment(RootComponent);
    PickupMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    bIsActive = true;
    bIsCollectible = false;
    bIsCurrencyPickup = false;
    CurrencyAmount = 0;
    HealthAmount = 0.0f;
    DamageBoostMultiplier = 2.0f;
    BoostDuration = 10.0f;
    MessageDisplayTime = 2.0f;

    CurrencyMessage = TEXT("Collected {0} coins!");
    CollectibleMessage = TEXT("Collectible Found!");
    MessageColor = FLinearColor(1.0f, 0.8f, 0.0f, 1.0f);


    bEnableMagneticPickup = true;
    MagneticRange = 500.0f;
    MagneticSpeed = 500.0f;
    MagneticAcceleration = 1000.0f;
    bDebugMagneticRange = false;
    bIsMovingToPlayer = false;
    TargetPlayer = nullptr;

    PickupSound = nullptr;
    CurrencyPickupSound = nullptr;
    HealthPickupSound = nullptr;
    CollectiblePickupSound = nullptr;
    AudioVolumeMultiplier = 1.0f;
}

void APickup::BeginPlay()
{
    Super::BeginPlay();
    CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &APickup::OnPickupCollected);
}

void APickup::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bIsActive && bEnableMagneticPickup)
    {
        if (!bIsMovingToPlayer)
        {
            CheckForPlayerInRange();
        }
        else if (TargetPlayer)
        {
            MoveTowardsPlayer(DeltaTime);
        }


        if (bDebugMagneticRange)
        {
            DrawDebugSphere(GetWorld(), GetActorLocation(), MagneticRange, 24, FColor::Yellow, false, -1.0f, 0, 1.0f);
        }
    }
}

void APickup::CheckForPlayerInRange()
{

    ABasePlayer* Player = Cast<ABasePlayer>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
    if (!Player)
        return;


    float DistanceToPlayer = FVector::Distance(GetActorLocation(), Player->GetActorLocation());
    if (DistanceToPlayer <= MagneticRange)
    {
        TargetPlayer = Player;
        bIsMovingToPlayer = true;

        if (bDebugMagneticRange)
        {
            UE_LOG(LogTemp, Display, TEXT("Pickup %s is now attracted to player (distance: %.2f)"),
                *GetName(), DistanceToPlayer);
        }
    }
}

void APickup::MoveTowardsPlayer(float DeltaTime)
{
    if (!TargetPlayer || !bIsActive)
    {
        bIsMovingToPlayer = false;
        return;
    }


    FVector Direction = TargetPlayer->GetActorLocation() - GetActorLocation();
    float DistanceToPlayer = Direction.Size();


    if (DistanceToPlayer < 50.0f)
    {
        WasCollected(TargetPlayer);
        return;
    }

    Direction.Normalize();


    float CurrentSpeed = FMath::Min(MagneticSpeed + (MagneticAcceleration * (1.0f - (DistanceToPlayer / MagneticRange))),
        MagneticSpeed * 3.0f);


    FVector NewLocation = GetActorLocation() + (Direction * CurrentSpeed * DeltaTime);
    SetActorLocation(NewLocation, true);

    if (bDebugMagneticRange && FMath::Fmod(GetWorld()->GetTimeSeconds(), 0.5f) < 0.1f)
    {
        UE_LOG(LogTemp, Display, TEXT("Moving pickup %s to player. Distance: %.2f, Speed: %.2f"),
            *GetName(), DistanceToPlayer, CurrentSpeed);
    }
}

void APickup::PlayPickupAudio()
{
    USoundBase* SoundToPlay = nullptr;

  
    if (bIsCurrencyPickup && CurrencyPickupSound)
    {
        SoundToPlay = CurrencyPickupSound;
    }
    else if (HealthAmount > 0 && HealthPickupSound)
    {
        SoundToPlay = HealthPickupSound;
    }
    else if (bIsCollectible && CollectiblePickupSound)
    {
        SoundToPlay = CollectiblePickupSound;
    }
    else if (PickupSound) 
    {
        SoundToPlay = PickupSound;
    }

  
    if (SoundToPlay)
    {
        UGameplayStatics::PlaySoundAtLocation(
            this,
            SoundToPlay,
            GetActorLocation(),
            AudioVolumeMultiplier
        );
    }
}

void APickup::OnPickupCollected(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    ABasePlayer* Player = Cast<ABasePlayer>(OtherActor);
    if (Player && bIsActive)
    {
        PlayPickupAudio();
        WasCollected(Player);
    }
}

void APickup::DisplayPickupMessage(const FString& Message, float DisplayTime)
{
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, DisplayTime, MessageColor.ToFColor(true), Message);
    }
}

void APickup::WasCollected_Implementation(ABasePlayer* Player)
{
    if (Player)
    {
       

        UStatComponent* PlayerStats = Player->FindComponentByClass<UStatComponent>();
        if (PlayerStats)
        {
            if (HealthAmount > 0)
            {
                float OldHealth = PlayerStats->CurrentHealth;
                PlayerStats->CurrentHealth = FMath::Clamp(PlayerStats->CurrentHealth + HealthAmount, 0.f, PlayerStats->MaxHealth);
                PlayerStats->BroadcastHealth();
            }

            if (bIsCurrencyPickup && CurrencyAmount > 0)
            {
                bool CurrencyAdded = PlayerStats->AddCurrency(CurrencyAmount);
                if (CurrencyAdded)
                {
                    FString MessageToDisplay = CurrencyMessage;
                    FString AmountStr = FString::FromInt(CurrencyAmount);
                    FString FormattedMessage = MessageToDisplay.Replace(TEXT("{0}"), *AmountStr);
                    DisplayPickupMessage(FormattedMessage, MessageDisplayTime);
                }
            }
        }

        if (DamageBoostMultiplier > 1.0f && BoostDuration > 0.0f)
        {
            TArray<AActor*> AttachedActors;
            Player->GetAttachedActors(AttachedActors);
            for (AActor* Actor : AttachedActors)
            {
                ABaseWeapon* Weapon = Cast<ABaseWeapon>(Actor);
                if (Weapon)
                {
                    Weapon->ApplyDamageBoost(DamageBoostMultiplier, BoostDuration);
                    break;
                }
            }
        }
    }

    if (bIsCollectible && !bIsCurrencyPickup)
    {
        DisplayPickupMessage(CollectibleMessage, MessageDisplayTime);
    }

    SetActive(false);
    Destroy();
}

bool APickup::IsActive() const
{
    return bIsActive;
}

void APickup::SetActive(bool NewActiveState)
{
    bIsActive = NewActiveState;
    SetActorHiddenInGame(!bIsActive);
    CollisionSphere->SetCollisionEnabled(bIsActive ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
}