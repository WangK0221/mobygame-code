// Copyright (C) RenZhai.2023.All Rights Reserved.


#include "UI_ItemSlot.h"

UUI_ItemSlot::UUI_ItemSlot(const FObjectInitializer& ObjectInitializer)
{
	Glod = 0;
}

void UUI_ItemSlot::NativeConstruct()
{
	Super::NativeConstruct();
}

void UUI_ItemSlot::OnClickedWidget()
{
	Super::OnClickedWidget();
}

int32 UUI_ItemSlot::GetGold()
{
	return Glod;
}

void UUI_ItemSlot::UpdateGlod(int32 InNewGlod)
{
	Glod = InNewGlod;
}
