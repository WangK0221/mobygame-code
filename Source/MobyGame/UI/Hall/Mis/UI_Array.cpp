// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_Array.h"
#include "Components/Border.h"
#include "Components/Button.h"

void UUI_Array::NativeConstruct()
{
	Super::NativeConstruct();
}

void UUI_Array::NativeDestruct()
{
	Super::NativeDestruct();
}

bool UUI_Array::AddChildIn(UWidget *SlotWidget)
{
	if (Array)
	{
		if (Array->AddChild(SlotWidget))
		{
			return true;
		}
	}

	return false;
}

void UUI_Array::RemoveAllChild()
{
	if (Array)
	{
		Array->ClearChildren();
	}
}

bool UUI_Array::IsWidgetArrayOpen()
{
	return Array->GetChildrenCount() > 0;
}

UWidget* UUI_Array::GetArrayChild()
{
	return Array != NULL ? Array->GetChildAt(0) : NULL;
}
