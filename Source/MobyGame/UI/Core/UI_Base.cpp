// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_Base.h"
#include "../../MobyGamePlayerState.h"
#include "MobyGame/MobyGameState.h"
#include "Animation/WidgetAnimation.h"
#include "../Game/Tip/UI_Tip.h"
#include "MobyGame/Core/PlayerControllerBase.h"
#include "MobyGame/Core/HUDBase.h"

UUI_Base::UUI_Base(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	TipPtr = NULL;
}

UWidgetAnimation* UUI_Base::GetNameWidgetAnimation(const FString& WidgetAnimationName) const
{
	if (UWidgetBlueprintGeneratedClass* WidgetBlueprintGenerated = Cast<UWidgetBlueprintGeneratedClass>(GetClass()))
	{
		TArray<UWidgetAnimation*> TArrayAnimations = WidgetBlueprintGenerated->Animations;
		UWidgetAnimation** MyTempAnimation = TArrayAnimations.FindByPredicate([&](const UWidgetAnimation* OurAnimation) {return OurAnimation->GetFName().ToString() == (WidgetAnimationName + FString("_INST")); });
		return *MyTempAnimation;
	}

	return nullptr;
}

AMobyGameHUD* UUI_Base::GetHUD()
{
	return Cast<AMobyGameHUD>(GetWorld()->GetFirstPlayerController()->GetHUD());
}

AMobyGamePlayerState* UUI_Base::GetPlayerState()
{
	return GetWorld()->GetFirstPlayerController()->GetPlayerState<AMobyGamePlayerState>();
}

AMobyGameState* UUI_Base::GetGameState()
{
	return GetWorld()->GetGameState<AMobyGameState>();
}

void UUI_Base::SetPlayerID(int64 InPlayerID)
{
	PlayerID = InPlayerID;
}

UWidget* UUI_Base::GetTip()
{
	if (!TipPtr)
	{
		if (TipClass)
		{
			TipPtr = CreateWidget<UUI_Tip>(GetWorld(), TipClass);
		}	
	}

	return TipPtr;
}

void UUI_Base::Print(const FName& InContent)
{
	Print(InContent.ToString());
}

void UUI_Base::Print(const FText& InContent)
{
	Print(InContent.ToString());
}

void UUI_Base::Print(const FString& InContent)
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, InContent);
	}
}

void UUI_Base::LogPrint(const FText& InContent)
{
	if (AHUDBase* InHUD = GetWorld()->GetFirstPlayerController()->GetHUD<AHUDBase>())
	{
		InHUD->LogPrint(InContent);
	}
}

void UUI_Base::ErrorPrint(const FText& InContent)
{
	if (AHUDBase* InHUD = GetWorld()->GetFirstPlayerController()->GetHUD<AHUDBase>())
	{
		InHUD->ErrorPrint(InContent);
	}
}

void UUI_Base::WarningPrint(const FText& InContent)
{
	if (AHUDBase* InHUD = GetWorld()->GetFirstPlayerController()->GetHUD<AHUDBase>())
	{
		InHUD->WarningPrint(InContent);
	}
}

void UUI_Base::CommonPrint(const FText& InContent)
{
	if (AHUDBase* InHUD = GetWorld()->GetFirstPlayerController()->GetHUD<AHUDBase>())
	{
		InHUD->CommonPrint(InContent);
	}
}

void UUI_Base::CreateWindows(const FText& InButtonName, const FText& InButtonContent, uint8 InProtocol)
{
	if (APlayerControllerBase* InPlayerController = GetWorld()->GetFirstPlayerController<APlayerControllerBase>())
	{
		InPlayerController->CreateWindows(InButtonName, InButtonContent, InProtocol);
	}
}