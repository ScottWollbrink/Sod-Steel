// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "PlayerAnimInstance.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAnimationEnded);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFireRangedAttack);
/**
 *
 */
UCLASS()
class SODNSTEEL_API UPlayerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Update)
	float Velocity;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Update)
	float Direction;
public:
		virtual void NativeUpdateAnimation(float DeltaSeconds) override;

		UFUNCTION(BlueprintCallable)
		void AttackAnimation();

		UFUNCTION(BlueprintCallable)
		void DeathAnimation();

		UFUNCTION(BlueprintCallable)
		void RangedAttackAnimation();

		UFUNCTION(BlueprintCallable)
		void MagicAttackAnimation();

		UFUNCTION(BlueprintCallable)
		void BossRingAttackTellograph();
		// remove after testing

		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Preview Test")
		bool bTriggerPreviewUpdate = false;

		UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = Deligate)
		FOnAnimationEnded OnDeathEnded;

		UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = Deligate)
		FOnAnimationEnded OnSwingFollowThroughEnded;

		UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = Deligate)
		FOnFireRangedAttack OnFireRangedAttack;


protected:
	UFUNCTION(BlueprintNativeEvent)
	void PreviewWindowUpdate();

	virtual void PreviewWindowUpdate_Implementation();

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	FName ActionSlotName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Death Animation")
	TArray<UAnimSequenceBase*> DeathAssets;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	UAnimSequenceBase* CurrentDeathAnimation;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Attack Animation")
	TArray<UAnimSequenceBase*> AttackAssets;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Impact Animation")
	TArray<UAnimSequenceBase*> ImpactAssets;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Slash Animation")
	TArray<UAnimSequenceBase*> SlashAssets;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Bow Animation")
	UAnimSequence* RangedAttackAsset;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Magic Animation")
	UAnimSequence* MagicAttackAsset;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ring Attack Animation")
	UAnimSequence* RingAttackAsset;

private:
	void DeathEnded();

};
