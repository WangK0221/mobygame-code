// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_HealthBar.h"
#include "Components/ProgressBar.h"
#include "ThreadManage.h"
#include "../Buff/UI_Buff.h"
#if PLATFORM_WINDOWS
#pragma optimize("",off) 
#endif

UUI_HealthBar::UUI_HealthBar(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	PlayerID = INDEX_NONE;
}

void UUI_HealthBar::NativeConstruct()
{
	Super::NativeConstruct();
}

void UUI_HealthBar::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	//GEngine->AddOnScreenDebugMessage(-1, InDeltaTime,FColor::Red,
	//	FString::Printf(TEXT("%i"), Buff->GetPlayerID()));
}

void UUI_HealthBar::BindDelegate()
{
	if (AMobyGameState* InState = GetGameState())
	{
		UpdateDelegateHandle = InState->UpdateBuffInfoDelegate.AddUObject(this, &UUI_HealthBar::UpdateCD);
		EndDelegateHandle = InState->EndBuffInfoDelegate.AddUObject(this, &UUI_HealthBar::EndUpdateCD);
	}
	else
	{
		GThread::Get()->GetCoroutines().BindLambda(0.3f, [&]()
		{
			BindDelegate();
		});
	}
}

void UUI_HealthBar::RemoveDelegate()
{
	if (AMobyGameState* InState = GetGameState())
	{
		if (UpdateDelegateHandle.IsValid())
		{
			InState->UpdateBuffInfoDelegate.Remove(UpdateDelegateHandle);
		}

		if (EndDelegateHandle.IsValid())
		{
			InState->EndBuffInfoDelegate.Remove(EndDelegateHandle);
		}
	}
}

void UUI_HealthBar::SetPlayerID(int64 InPlayerID)
{
	PlayerID = InPlayerID;
	Buff->SetPlayerID(PlayerID);

	BindDelegate();
}

int64 UUI_HealthBar::GetPlayerID()
{
	return PlayerID;
}

void UUI_HealthBar::UpdateCD(int64 InPlayerID, int32 InSlotID, float MaxCD)
{
	if (Buff)
	{
		Buff->UpdateCD(InPlayerID, InSlotID, MaxCD);
	}
}

void UUI_HealthBar::EndUpdateCD(int64 InPlayerID, int32 InSlotID)
{
	if (Buff)
	{
		Buff->RemoveCD(InPlayerID, InSlotID);
	}
}

void UUI_HealthBar::SetHealth(float InPercentage)
{
	if (Health)
	{
		Health->SetPercent(InPercentage);
	}
}

void UUI_HealthBar::SetColor(const FLinearColor& InColor)
{
	if (Health)
	{
		Health->SetFillColorAndOpacity(InColor);
	}
}

#if PLATFORM_WINDOWS
#pragma optimize("",on) 
#endif
