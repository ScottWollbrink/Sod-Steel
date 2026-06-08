// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/BirdCompanionAnimInstance.h"
#include "KismetAnimationLibrary.h"


void UBirdCompanionAnimInstance::PreviewWindowUpdate_Implementation()
{
}

void UBirdCompanionAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
    Super::NativeUpdateAnimation(DeltaSeconds);

    APawn* Pawn = TryGetPawnOwner();

    if (Pawn)
    {
        FVector ReturnValue = Pawn->GetVelocity();
        FRotator Rotation = Pawn->GetActorRotation();
        float Dir = CalculateDirection(ReturnValue, Rotation);
        Velocity = ReturnValue.Size();
        Direction = Dir;


    }
    else
    {

        PreviewWindowUpdate();
    }
}
