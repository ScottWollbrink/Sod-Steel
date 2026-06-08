//// Fill out your copyright notice in the Description page of Project Settings.
//#pragma once
//
//#include "CoreMinimal.h"
//#include "Blueprint/UserWidget.h"
//#include "Components/Image.h"
//#include "Components/TextBlock.h"
//#include "Components/CanvasPanel.h"
//#include "Actors/AchievementSubsystem.h"
//#include "PopupAchievement.generated.h"
//
///**
// * Widget for displaying achievement popups
// */
//UCLASS()
//class SODNSTEEL_API UPopupAchievement : public UUserWidget
//{
//    GENERATED_BODY()
//
//public:
//    // Remove the constructor - UUserWidget doesn't allow custom constructors
//
//    // Override the native UMG functions
//    virtual void NativeConstruct() override;
//    virtual void NativeDestruct() override;
//    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
//
//    // Called to display achievement information
//    void DisplayAchievement(const FAchievementData& Achievement);
//
//    // Called to play the show animation
//    UFUNCTION(BlueprintCallable, Category = "Achievement")
//    void PlayShowAnimation();
//
//    // Called to play the hide animation
//    UFUNCTION(BlueprintCallable, Category = "Achievement")
//    void PlayHideAnimation();
//
//    // Called when hide animation is complete
//    UFUNCTION(BlueprintCallable, Category = "Achievement")
//    void OnHideAnimationFinished();
//
//    // Timer handle for auto-hiding the popup
//    FTimerHandle AutoHideTimerHandle;
//
//protected:
//    // UI Components
//    UPROPERTY(meta = (BindWidget))
//    UCanvasPanel* RootCanvas;
//
//    UPROPERTY(meta = (BindWidget))
//    UImage* BackgroundImage;
//
//    UPROPERTY(meta = (BindWidget))
//    UImage* AchievementIcon;
//
//    UPROPERTY(meta = (BindWidget))
//    UTextBlock* TitleText;
//
//    UPROPERTY(meta = (BindWidget))
//    UTextBlock* DescriptionText;
//
//    // Animation properties
//    float ShowDuration = 0.5f;
//    float HideDuration = 0.5f;
//    float DisplayDuration = 3.0f;
//
//    // Animation state
//    bool bIsShowing = false;
//    bool bIsHiding = false;
//    float AnimationTime = 0.0f;
//
//    // Initial and target positions for animations
//    FVector2D OffScreenPosition;
//    FVector2D OnScreenPosition;
//};

