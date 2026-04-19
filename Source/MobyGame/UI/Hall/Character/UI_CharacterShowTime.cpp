// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_CharacterShowTime.h"

FReply UUI_CharacterShowTime::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	/*{
		if (GetCurrentPlayerController<AH_PlayerController>())
		{
			GetCurrentPlayerController<AH_PlayerController>()->UpdateDragAndDropPostion(InMouseEvent.GetCursorDelta().X, 1);
		}
	}*/

	return Super::NativeOnMouseMove(InGeometry, InMouseEvent);
}

void UUI_CharacterShowTime::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	//if (GetCurrentPlayerController<AH_PlayerController>())
	//{
	//	GetCurrentPlayerController<AH_PlayerController>()->bIsUIPreviewActorEnter = true;
	//}
}

void UUI_CharacterShowTime::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	//if (GetCurrentPlayerController<AH_PlayerController>())
	//{
	//	GetCurrentPlayerController<AH_PlayerController>()->bIsUIPreviewActorEnter = false;
	//}
}
