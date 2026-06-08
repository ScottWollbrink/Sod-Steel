//// Fill out your copyright notice in the Description page of Project Settings.
//#include "Widgets/PopupAchievement.h"
//#include "Actors/AchievementSubsystem.h"
//#include "Kismet/GameplayStatics.h"
//#include "Components/CanvasPanelSlot.h"
//#include "Blueprint/WidgetLayoutLibrary.h"
//#include "Materials/MaterialInstanceDynamic.h"
//
//// Remove the constructor
//
//void UPopupAchievement::NativeConstruct()
//{
//    Super::NativeConstruct();
//
//    // Set up the widget components if they weren't bound
//    if (!RootCanvas)
//    {
//        RootCanvas = NewObject<UCanvasPanel>(this, TEXT("RootCanvas"));
//        if (RootCanvas)
//        {
//            // Don't set RootWidget directly, use a different approach
//            if (!GetRootWidget())
//            {
//                // Add the canvas to the widget tree
//                UPanelWidget* RootPanel = Cast<UPanelWidget>(GetRootWidget());
//                if (!RootPanel)
//                {
//                    // If there's no root panel, we need to create our own hierarchy
//                    RootPanel = RootCanvas;
//                }
//            }
//        }
//    }
//
//    if (!BackgroundImage && RootCanvas)
//    {
//        BackgroundImage = NewObject<UImage>(this, TEXT("BackgroundImage"));
//        if (BackgroundImage)
//        {
//            // Set up background image
//            UCanvasPanelSlot* BGSlot = RootCanvas->AddChildToCanvas(BackgroundImage);
//            BGSlot->SetSize(FVector2D(400.0f, 100.0f));
//            BGSlot->SetPosition(FVector2D(0.0f, 0.0f));
//
//            // Create a dynamic material for the background
//            UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(
//                LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial")), this);
//            if (DynamicMaterial)
//            {
//                DynamicMaterial->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.1f, 0.1f, 0.1f, 0.8f));
//                BackgroundImage->SetBrushFromMaterial(DynamicMaterial);
//            }
//        }
//    }
//
//    if (!AchievementIcon && RootCanvas)
//    {
//        AchievementIcon = NewObject<UImage>(this, TEXT("AchievementIcon"));
//        if (AchievementIcon)
//        {
//            // Set up achievement icon
//            UCanvasPanelSlot* IconSlot = RootCanvas->AddChildToCanvas(AchievementIcon);
//            IconSlot->SetSize(FVector2D(80.0f, 80.0f));
//            IconSlot->SetPosition(FVector2D(10.0f, 10.0f));
//        }
//    }
//
//    if (!TitleText && RootCanvas)
//    {
//        TitleText = NewObject<UTextBlock>(this, TEXT("TitleText"));
//        if (TitleText)
//        {
//            // Set up title text
//            UCanvasPanelSlot* TitleSlot = RootCanvas->AddChildToCanvas(TitleText);
//            TitleSlot->SetSize(FVector2D(300.0f, 30.0f));
//            TitleSlot->SetPosition(FVector2D(100.0f, 15.0f));
//
//            TitleText->SetText(FText::FromString(TEXT("Achievement Unlocked!")));
//            TitleText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
//
//            // Set font size and style
//            FSlateFontInfo FontInfo = TitleText->GetFont();
//            FontInfo.Size = 18;
//            TitleText->SetFont(FontInfo);
//        }
//    }
//
//    if (!DescriptionText && RootCanvas)
//    {
//        DescriptionText = NewObject<UTextBlock>(this, TEXT("DescriptionText"));
//        if (DescriptionText)
//        {
//            // Set up description text
//            UCanvasPanelSlot* DescSlot = RootCanvas->AddChildToCanvas(DescriptionText);
//            DescSlot->SetSize(FVector2D(300.0f, 50.0f));
//            DescSlot->SetPosition(FVector2D(100.0f, 45.0f));
//
//            DescriptionText->SetText(FText::FromString(TEXT("Achievement description goes here")));
//            DescriptionText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
//
//            // Set font size and style
//            FSlateFontInfo FontInfo = DescriptionText->GetFont();
//            FontInfo.Size = 14;
//            DescriptionText->SetFont(FontInfo);
//        }
//    }
//
//    // Set initial position (off-screen)
//    FVector2D ViewportSize = UWidgetLayoutLibrary::GetViewportSize(this);
//    OffScreenPosition = FVector2D(ViewportSize.X, 20.0f);
//    OnScreenPosition = FVector2D(ViewportSize.X - 420.0f, 20.0f);
//
//    if (RootCanvas)
//    {
//        RootCanvas->SetRenderTranslation(OffScreenPosition);
//        RootCanvas->SetRenderOpacity(0.0f);
//    }
//
//    // Enable tick for animations
//    SetIsFocusable(false);
//}
//
//void UPopupAchievement::NativeDestruct()
//{
//    // Clear any pending timers
//    if (GetWorld())
//    {
//        GetWorld()->GetTimerManager().ClearTimer(AutoHideTimerHandle);
//    }
//
//    Super::NativeDestruct();
//}
//
//void UPopupAchievement::DisplayAchievement(const FAchievementData& Achievement)
//{
//    // Set the achievement information
//    if (TitleText)
//    {
//        TitleText->SetText(FText::FromString(Achievement.Title));
//    }
//
//    if (DescriptionText)
//    {
//        DescriptionText->SetText(FText::FromString(Achievement.Description));
//    }
//
//    if (AchievementIcon && Achievement.Icon)
//    {
//        AchievementIcon->SetBrushFromTexture(Achievement.Icon);
//    }
//    else if (AchievementIcon)
//    {
//        // Set a default icon if none is provided
//        AchievementIcon->SetBrushFromTexture(LoadObject<UTexture2D>(nullptr, TEXT("/Engine/EditorResources/S_Actor")));
//    }
//}
//
//void UPopupAchievement::PlayShowAnimation()
//{
//    // Reset animation state
//    bIsShowing = true;
//    bIsHiding = false;
//    AnimationTime = 0.0f;
//
//    // Make sure the widget is visible
//    SetVisibility(ESlateVisibility::Visible);
//
//    // Set a timer to auto-hide after display duration
//    if (GetWorld())
//    {
//        GetWorld()->GetTimerManager().SetTimer(
//            AutoHideTimerHandle,
//            this,
//            &UPopupAchievement::PlayHideAnimation,
//            DisplayDuration,
//            false
//        );
//    }
//}
//
//void UPopupAchievement::PlayHideAnimation()
//{
//    // Clear any existing hide timer
//    if (GetWorld())
//    {
//        GetWorld()->GetTimerManager().ClearTimer(AutoHideTimerHandle);
//    }
//
//    // Set animation state
//    bIsShowing = false;
//    bIsHiding = true;
//    AnimationTime = 0.0f;
//}
//
//void UPopupAchievement::OnHideAnimationFinished()
//{
//    // Hide the widget
//    SetVisibility(ESlateVisibility::Hidden);
//
//    // Get the achievement subsystem and tell it to show the next popup
//    UAchievementSubsystem* AchievementSubsystem = UGameplayStatics::GetGameInstance(GetWorld())->GetSubsystem<UAchievementSubsystem>();
//    if (AchievementSubsystem)
//    {
//        AchievementSubsystem->ShowNextAchievementPopup();
//    }
//}
//
//void UPopupAchievement::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
//{
//    Super::NativeTick(MyGeometry, InDeltaTime);
//
//    // Handle animations
//    if (bIsShowing)
//    {
//        AnimationTime += InDeltaTime;
//        float Progress = FMath::Min(AnimationTime / ShowDuration, 1.0f);
//
//        // Interpolate position and opacity
//        if (RootCanvas)
//        {
//            FVector2D NewPosition = FMath::Lerp(OffScreenPosition, OnScreenPosition, Progress);
//            RootCanvas->SetRenderTranslation(NewPosition);
//            RootCanvas->SetRenderOpacity(Progress);
//        }
//
//        // Check if animation is complete
//        if (Progress >= 1.0f)
//        {
//            bIsShowing = false;
//        }
//    }
//    else if (bIsHiding)
//    {
//        AnimationTime += InDeltaTime;
//        float Progress = FMath::Min(AnimationTime / HideDuration, 1.0f);
//
//        // Interpolate position and opacity
//        if (RootCanvas)
//        {
//            FVector2D NewPosition = FMath::Lerp(OnScreenPosition, OffScreenPosition, Progress);
//            RootCanvas->SetRenderTranslation(NewPosition);
//            RootCanvas->SetRenderOpacity(1.0f - Progress);
//        }
//
//        // Check if animation is complete
//        if (Progress >= 1.0f)
//        {
//            bIsHiding = false;
//            OnHideAnimationFinished();
//        }
//    }
//}