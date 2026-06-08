// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/SkillNode.h"

int32 USkillNode::GetCostForLevel(int32 Level) const
{
    if (CustomCosts.Num() == MaxLevel)    return CustomCosts[Level];
    return FMath::RoundToInt(BaseCost * FMath::Pow(CostMultiplier, Level));
}

