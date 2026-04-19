// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_RoomCountDown.h"
#include "MobyGame/Room/RoomGameState.h"
#include "Components/TextBlock.h"
#include "MobyGame/Common/MethodUnit.h"

void UUI_RoomCountDown::NativeConstruct()
{
	Super::NativeConstruct();

	RoomGameStatePtr = GetWorld()->GetGameState<ARoomGameState>();

	InitGameCountTime();
}

void UUI_RoomCountDown::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (RoomGameStatePtr.IsValid())
	{
		if (RoomGameStatePtr->IsStartCountDown())
		{
			ClientCountTime -= InDeltaTime;
			if (ClientCountTime <= 0.f)
			{
				ClientCountTime = 0.f;
			}
		}

		CountDown->SetText(FText::FromString(MethodUnit::GetCurrentCount(ClientCountTime)));
	}
}

void UUI_RoomCountDown::InitGameCountTime()
{
	if (RoomGameStatePtr.IsValid())
	{
		ClientCountTime = RoomGameStatePtr->GetMobaRoomGameTime();
	}
}
