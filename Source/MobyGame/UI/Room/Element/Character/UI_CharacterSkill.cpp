// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_CharacterSkill.h"
#include "../../UI_SelectMain.h"

void UUI_CharacterSkill::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (GetParents<UUI_SelectMain>())
	{
		GetParents<UUI_SelectMain>()->OpenSkillIintroduction();
	}
}

void UUI_CharacterSkill::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	if (GetParents<UUI_SelectMain>())
	{
		GetParents<UUI_SelectMain>()->CloseSkillIintroduction();
	}
}
