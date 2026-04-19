// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI_BaseCharacterElement.h"
#include "UI_CharacterElement.generated.h"


UCLASS()
class MOBYGAME_API UUI_CharacterElement : public UUI_BaseCharacterElement
{
	GENERATED_BODY()
	
public:

	virtual void ClickedIt();
};
