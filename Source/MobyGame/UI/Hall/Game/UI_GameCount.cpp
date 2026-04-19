// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_GameCount.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "../UI_HallMain.h"
#include "MobyGame/Hall/MobaGameHallPlayerController.h"
#include "../../../Common/MethodUnit.h"

//#include "LoginGameInstance.h"

UUI_GameCount::UUI_GameCount(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	ClientCountTime = INDEX_NONE;
}

void UUI_GameCount::NativeConstruct()
{
	Super::NativeConstruct();

	if (CancelButton)
	{
		CancelButton->OnPressed.AddDynamic(this, &UUI_GameCount::CancelMatching);
	}
}

void UUI_GameCount::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (GetCurrentPlayerController<AMobaGameHallPlayerController>())
	{
		if (ClientCountTime >= 0)
		{
			if (MainCount)
			{
				ClientCountTime += InDeltaTime;
				MainCount->SetText(FText::FromString(MethodUnit::GetCurrentCount(ClientCountTime)));

#pragma region TaskCode
				//if (ClientCountTime >= 10)
				//{
				//	ClientCountTime = INDEX_NONE;

				//	if (GetParents<UUI_HallMain>())
				//	{
				//		GetParents<UUI_HallMain>()->OpenWaitPeople();
				//	}
				//}
#pragma endregion TaskCode
			}
		}
	}
}

void UUI_GameCount::InitGameCountTime()
{
	ClientCountTime = 0.f;
}

void UUI_GameCount::CancelMatching()
{
	if (GetParents<UUI_HallMain>())
	{
		GetParents<UUI_HallMain>()->CancelMatching();
	}

	CloseTime();
}

void UUI_GameCount::CloseTime()
{
	ClientCountTime = INDEX_NONE;
}
