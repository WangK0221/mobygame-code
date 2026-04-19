// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_LinkRoomMain.h"
#include "MobyGame/Room/RoomGameState.h"

void UUI_LinkRoomMain::NativeConstruct()
{
	Super::NativeConstruct();
}

void UUI_LinkRoomMain::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (ARoomGameState *InRoomGameState = GetWorld()->GetGameState<ARoomGameState>())
	{
		if (InRoomGameState->IsStartCountDown())
		{
			RemoveFromParent();
		}
	}
}
