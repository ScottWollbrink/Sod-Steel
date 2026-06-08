// Public/Widgets/SkillLawnComponent.h
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Widgets/SkillNode.h"
#include "SkillLawnComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FNodeProgressedSig, USkillNode*, Node, int32, NewLevel);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SODNSTEEL_API USkillLawnComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USkillLawnComponent();

    UPROPERTY(VisibleAnywhere) TMap<FName, int32> Levels;      // id ? level

    UFUNCTION(BlueprintPure) int32 GetLevel(USkillNode* N) const;
    UFUNCTION(BlueprintPure) bool  IsMaxed(USkillNode* N) const;
    UFUNCTION(BlueprintPure) bool  HasAnyPoints(USkillNode* N) const;
    UFUNCTION(BlueprintPure) bool  CanSee(USkillNode* N) const;
    UFUNCTION(BlueprintPure) bool  CanUnlock(USkillNode* N) const;

    UFUNCTION(BlueprintCallable)   bool TryUnlock(USkillNode* N);

    UPROPERTY(BlueprintAssignable) FNodeProgressedSig OnNodeProgressed;

    // Fires every time the player equips a weapon through the lawn */
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeaponEquipped, const FName&, WeaponKey);

    UPROPERTY(BlueprintAssignable)
    FOnWeaponEquipped OnWeaponEquipped;

protected:
    virtual void BeginPlay() override;

    void SaveSkillLawnComponent();
    void LoadSkillLawnComponent();

private:
    class UStatComponent* StatComp = nullptr;
    const USkillNode* EquippedWeaponNode = nullptr;

};
