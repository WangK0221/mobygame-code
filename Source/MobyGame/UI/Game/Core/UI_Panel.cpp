// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_Panel.h"
#include "MobyGame/MobyGamePlayerState.h"
#include "../Character/InfoPanel/Info/UI_CharacterInfo.h"
#include "ThreadManage.h"
#include "MobyGame/MobyGameState.h"

UUI_Panel::UUI_Panel(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	PlayerID = INDEX_NONE;
}

void UUI_Panel::NativeConstruct()
{
	Super::NativeConstruct();

	BindDelegate();
}

void UUI_Panel::RequestUpdateSlot(const ECharacterAttributeType Type)
{
	if (PlayerID != INDEX_NONE)
	{
		if (AMobyGameState* InGameState = GetGameState())
		{
			InGameState->RequestCharacterAttribute(PlayerID, PlayerID, Type);
		}
	}
}

void UUI_Panel::ResponseUpdateSlot(int64 InPlayerID, const ECharacterAttributeType Type)
{

}

void UUI_Panel::BindDelegate()
{
	if (AMobyGameState* InGameState = GetGameState())
	{
		InGameState->SimpleUpdateAttributeDelegate.AddUObject(this, &UUI_Panel::ResponseUpdateSlot);
	}
	else
	{
		GThread::Get()->GetCoroutines().BindLambda(0.3f, [&]()
		{
			BindDelegate();
		});
	}
}

void UUI_Panel::SetPlayerID(const int64& InPlayerID)
{
	PlayerID = InPlayerID;
}
