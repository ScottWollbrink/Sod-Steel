// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/SkillLawnNode.h"
#include "Widgets/SkillNode.h"
#include "Components/HorizontalBox.h"
#include "Components/WidgetSwitcher.h"
#include "Components/Button.h"
#include "Widgets/SkillLawnComponent.h"
#include "Widgets/SkillTextBox.h"
#include "Actors/BasePlayerController.h"
#include "Blueprint/SlateBlueprintLibrary.h"
#include "Components/Image.h"

void USkillLawnNode::NativePreConstruct()
{
    if (SkillNode)
    {
        FButtonStyle Style = NodeButton->GetStyle();
        Style.Normal.SetResourceObject(SkillNode->NodeImage);
        Style.Hovered.SetResourceObject(SkillNode->NodeImage);
        Style.Pressed.SetResourceObject(SkillNode->NodeImage);
        NodeButton->SetStyle(Style);

        if (SkillNode->NodeIconImage)
            NodeIconImage->SetBrushFromTexture(SkillNode->NodeIconImage);
        else
            NodeIconImage->SetVisibility(ESlateVisibility::Hidden);
    }
}

void USkillLawnNode::NativeConstruct()
{
    Super::NativeConstruct();

    if (!NodeButton)           
    {
        UE_LOG(LogTemp, Error, TEXT("NodeButton is null on %s"), *GetName());
        return;                
    }

    if (SkillLawnComponent)
    {
        SkillLawnComponent->OnWeaponEquipped.
            AddUniqueDynamic(this, &USkillLawnNode::HandleWeaponEquipped);
    }
    NodeButton->OnClicked.AddDynamic(this, &USkillLawnNode::ButtonClicked);
    NodeButton->OnHovered.AddDynamic(this, &USkillLawnNode::ShowNodeInfo);
    NodeButton->OnUnhovered.AddDynamic(this, &USkillLawnNode::HideNodeInfo);

    IndicatorBoxes = { IndBox1, IndBox2, IndBox3 };
    IndicatorSwitchers = { IndSwitch1, IndSwitch2, IndSwitch3 };

    SkillLawnComponent = GetOwningPlayerPawn()
        ? GetOwningPlayerPawn()->FindComponentByClass<USkillLawnComponent>()
        : nullptr;

    OnNodeClicked.Unbind();
    if (SkillLawnComponent)
        OnNodeClicked.BindUFunction(SkillLawnComponent, FName("TryUnlock"));

    /* Hide unused indicators */
    const int32 MaxLevel = SkillNode ? SkillNode->MaxLevel : 0;
    for (int32 i = 0; i < IndicatorBoxes.Num(); ++i)
    {
        if (IndicatorBoxes[i])
        {
            IndicatorBoxes[i]->SetVisibility(
                i < MaxLevel ? ESlateVisibility::Visible 
                : ESlateVisibility::Collapsed);
        }
    }

    /* Show already-owned dots */
    const int32 CurrentLevel =
        SkillLawnComponent ? SkillLawnComponent->GetLevel(SkillNode) : 0;

    for (int32 i = 0; i < IndicatorSwitchers.Num(); ++i)
    {
        if (IndicatorSwitchers[i])
        {
            IndicatorSwitchers[i]->SetActiveWidgetIndex(
                i < CurrentLevel ? 1 : 0);
        }
    }

    if (SkillLawnComponent)
        SkillLawnComponent->OnNodeProgressed.AddUniqueDynamic(
            this, &USkillLawnNode::HandleNodeProgressed);
    if (SkillLawnComponent)
    {
        SkillLawnComponent->OnWeaponEquipped.
            AddUniqueDynamic(this, &USkillLawnNode::HandleWeaponEquipped);
    }

    RefreshVisibility();
}

/* ---------------------------------------------------------- */
void USkillLawnNode::ButtonClicked()
{
    if (OnNodeClicked.IsBound() && OnNodeClicked.Execute(SkillNode))
    {
        const int32 NewLevel =
            SkillLawnComponent ? SkillLawnComponent->GetLevel(SkillNode) : 0;
        FillIndicator(NewLevel);
        UpdateSkillTextPrice();
    }
}

void USkillLawnNode::FillIndicator(int32 Level)
{
    const int32 Index = Level - 1;
    if (IndicatorSwitchers.IsValidIndex(Index))
        IndicatorSwitchers[Index]->SetActiveWidgetIndex(1);
}

void USkillLawnNode::ShowNodeInfo()
{
    SkillTextBoxObject = CreateWidget<USkillTextBox>(GetOwningPlayer(), SkillTextBoxClass);
    SkillTextBoxObject->AddToViewport(999);

    SkillTextBoxObject->SetSkillName(SkillNode->DisplayName);
    UpdateSkillTextPrice();
    SkillTextBoxObject->SetSkillInfo(SkillNode->Description);

    FVector2D NodePos(0, 0);
    FVector2D Junk;
    USlateBlueprintLibrary::LocalToViewport(this, NodeButton->GetCachedGeometry(), FVector2D(0, 0), NodePos, Junk);

    //need to find the difference of the center positions of node and text box, then apply it to the text box. I HATE MATH!!
    //float XDiff = HalfTextBoxWidth - (NodeButton->GetCachedGeometry().GetAbsoluteSize().X);
    NodePos.X -= 50;

    SkillTextBoxObject->SetPositionInViewport(NodePos);
}

void USkillLawnNode::HideNodeInfo()
{
    SkillTextBoxObject->RemoveFromParent();
}

void USkillLawnNode::UpdateSkillTextPrice()
{
    if (SkillNode->MaxLevel == SkillLawnComponent->GetLevel(SkillNode))
    {
        SkillTextBoxObject->SetSkillPrice(-1); //-1 will cause the price widget to collapse, allowing just the name to take up the top space of the text box.
    }
    else
    {
        SkillTextBoxObject->SetSkillPrice(SkillNode->GetCostForLevel(SkillLawnComponent->GetLevel(SkillNode))); //otherwise, set the price.
    }
}

void USkillLawnNode::HandleNodeProgressed(USkillNode* Node, int32 NewLevel)
{
    if (Node == SkillNode)
    {
        FillIndicator(NewLevel);
        UpdateSkillTextPrice();
    }
    RefreshVisibility();          // update hidden/visible state
}


void USkillLawnNode::NativeDestruct()
{
    Super::NativeDestruct();

    if (SkillLawnComponent)
        SkillLawnComponent->OnNodeProgressed.RemoveDynamic(
            this, &USkillLawnNode::HandleNodeProgressed);
}

void USkillLawnNode::RefreshVisibility()
{
    if (!SkillLawnComponent || !SkillNode) return;

    const bool bShow = SkillLawnComponent->CanSee(SkillNode);
    SetVisibility(bShow ? ESlateVisibility::Visible
        : ESlateVisibility::Collapsed);
}

void USkillLawnNode::HandleWeaponEquipped(const FName& EquippedKey)
{
    if (!SkillNode || !SkillNode->bIsWeapon) return;

    const bool bIsThisOne = (SkillNode->WeaponKey == EquippedKey);

    if (EquippedGlow)
    {
        EquippedGlow->SetVisibility(
            bIsThisOne ? ESlateVisibility::Visible
            : ESlateVisibility::Hidden);
    }
}