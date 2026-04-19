// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../../Common/Character/Element/UI_BaseCharacterElement.h"
#include "UI_ShoppingElement.generated.h"

UCLASS()
class MOBYGAME_API UUI_ShoppingElement : public UUI_BaseCharacterElement
{
	GENERATED_BODY()

public:

	virtual void ClickedIt();

	FORCEINLINE void SetPriceAndMoney(int32 NewPrice, int32 NewMoney) { Price = NewPrice; Money = NewMoney; }
private:

	int32 Price;
	int32 Money;
};
