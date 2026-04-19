// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_WidgetArray.h"
#include "../UI_HallMain.h"
#include "Components/Border.h"
#include "Components/Button.h"

void UUI_WidgetArray::NativeConstruct()
{
	Super::NativeConstruct();

	if (CloseButton)
		CloseButton->OnReleased.AddDynamic(this, &UUI_WidgetArray::Close);
}

void UUI_WidgetArray::NativeDestruct()
{
	Super::NativeDestruct();
}

void UUI_WidgetArray::Close()
{
	if (GetParents<UUI_HallMain>())
	{
		GetParents<UUI_HallMain>()->CloseWidgetArray();
	}
}

void UUI_WidgetArray::WidgetMoveBegin()
{
	if (GetParents<UUI_HallMain>())
	{
		GetParents<UUI_HallMain>()->WidgetArrayMove();
	}
}

void UUI_WidgetArray::WidgetMoveEnd()
{
	if (GetParents<UUI_HallMain>())
	{
		GetParents<UUI_HallMain>()->WidgetArrayEnd();
	}
}
