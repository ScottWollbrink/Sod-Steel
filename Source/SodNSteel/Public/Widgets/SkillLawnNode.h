// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
class USkillLawnComponent;

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SkillNode.h"
#include "SkillLawnComponent.h"
#include "SkillLawnNode.generated.h"


class UButton;              
class UHorizontalBox;
class UWidgetSwitcher;
class USkillNode;
class UImage;



DECLARE_DYNAMIC_DELEGATE_RetVal_OneParam(bool, FNodeClickedDelegate, class USkillNode*, SkillNode);

/**
 * 
 */
UCLASS()
class SODNSTEEL_API USkillLawnNode : public UUserWidget
{
	GENERATED_BODY()
	
public:
	FNodeClickedDelegate OnNodeClicked;

protected:

	UPROPERTY(BlueprintReadOnly, EditInstanceOnly)
	class USkillNode* SkillNode; //Not sure how to use this :(

	//Wish I could add stuff to these arrays in blueprint but no.
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TArray<class UHorizontalBox*> IndicatorBoxes; //Used to collapse nodes that aren't needed. 
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TArray<class UWidgetSwitcher*> IndicatorSwitchers; //Used to switch an indicator to a full circle.


	//Indicator boxes (holds indicator dot, spacer, and switch)
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UHorizontalBox* IndBox1;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UHorizontalBox* IndBox2;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UHorizontalBox* IndBox3;



	//Indicator switches (changes the circles to full)
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UWidgetSwitcher* IndSwitch1;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UWidgetSwitcher* IndSwitch2;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UWidgetSwitcher* IndSwitch3;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UImage* NodeIconImage;

	// Simple glow / outline that is shown ONLY when this node’s weapon is equipped *
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UImage* EquippedGlow;

	UFUNCTION()
	void HandleWeaponEquipped(const FName& EquippedKey);

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UButton* NodeButton;
	

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<UUserWidget> SkillTextBoxClass;

	virtual void NativePreConstruct() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct()  override;


	UFUNCTION()
	void HandleNodeProgressed(USkillNode* Node, int32 NewLevel);

	UFUNCTION()
	void ButtonClicked();
	void FillIndicator(int32 Level);

	UFUNCTION()
	void ShowNodeInfo();
	UFUNCTION()
	void HideNodeInfo();

private:
	//I CANNOT GET HALF THE WIDTH OF THE TEXT BOX BECAUSE IT'S JUST 0 ON CREATION.
	//float HalfTextBoxWidth;

	class USkillTextBox* SkillTextBoxObject;
	int32 MaxIndicators = 0;   // if you leave it you may initialise here
	USkillLawnComponent* SkillLawnComponent = nullptr;

	void UpdateSkillTextPrice();
	void RefreshVisibility();


};
