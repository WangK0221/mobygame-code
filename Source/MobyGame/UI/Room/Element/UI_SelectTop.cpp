// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_SelectTop.h"
#include "Components/TextBlock.h"
//#include "PlayerController.h"
//#include "LoginGameInstance.h"

UUI_SelectTop::UUI_SelectTop(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	NewTime = 20;
}

void UUI_SelectTop::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	/*if (GetCurrentPlayerController<AH_PlayerController>())
	{
		if (NewTime != INDEX_NONE)
		{
			if (CountTime)
			{
				NewTime -= InDeltaTime;

				CountTime->SetText(FText::FromString(GetCurrentPlayerController<AH_PlayerController>()->GetCurrentCount(NewTime)));

				if (NewTime <= 0)
				{
					NewTime = INDEX_NONE;

					GetCurrentGameInstance<ULoginGameInstance>()->OpenLinkLevel();

					GetCurrentPlayerController<AH_PlayerController>()->MinimizedWindow();
				}
			}
		}
	}*/
}
