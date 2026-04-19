// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_Bar.h"
#include "MobyGame/MobyGamePlayerState.h"
#include "ThreadManage.h"
#include "UI_Slot.h"
#include "MobyGame/MobyPawn.h"

void UUI_Bar::NativeConstruct()
{
	Super::NativeConstruct();

}

void UUI_Bar::BindDelegate()
{
	if (AMobyGamePlayerState* InPlayerState = GetPlayerState())
	{
		//?󶨳????UI
		InPlayerState->InitSlotsDelegate.AddLambda([&](const TArray<int32> &InKeys)
		{
			LayoutSlot(InKeys);
		});

		//?󶨸?¶????lot
		InPlayerState->UpdateSlotDelegate.AddLambda([&](int32 InID)
		{
			CallSlotBreak<UUI_Slot>([&](UUI_Slot* InSlot)->bool
			{
				if (InSlot->GetSlotID() == InID)
				{
					InSlot->UpdateSlot();
					return false;
				}

				return true;				
			});
		});

		//??ʼ???D
		InPlayerState->StartUpdateCDSlotDelegate.AddLambda([&](int32 InID)
		{
			CallSlotBreak<UUI_Slot>([&](UUI_Slot* InSlot)->bool
			{
				if (InSlot->GetSlotID() == InID)
				{
					InSlot->StartUpdateCD();
					return false;
				}

				return true;				
			});
		});

		//????CD
		InPlayerState->EndUpdateCDSlotDelegate.AddLambda([&](int32 InID)
		{
			CallSlotBreak<UUI_Slot>([&](UUI_Slot* InSlot)->bool
			{
				if (InSlot->GetSlotID() == InID)
				{
					InSlot->EndUpdateCD();
					return false;
				}

				return true;				
			});
		});
	}
	else
	{	
		GThread::Get()->GetCoroutines().BindLambda(0.3f, [&]()
		{
			BindDelegate();
		});
	}
}
