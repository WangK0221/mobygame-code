// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../../Core/UI_CoreBase.h"
#include "UI_CharacterSkill.generated.h"

class UUI_SelectMain;

UCLASS()
class MOBYGAME_API UUI_CharacterSkill : public UUI_CoreBase
{
	GENERATED_BODY()
	
protected:

	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);

	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent);
};
