// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "BirdCompanionAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class SODNSTEEL_API UBirdCompanionAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Update)
	float Velocity;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Update)
	float Direction;
	UFUNCTION(BlueprintNativeEvent)
	void PreviewWindowUpdate(); 
	virtual void PreviewWindowUpdate_Implementation();


public:
	virtual void NativeUpdateAnimation(float DeltaSeconds) override; 
};
