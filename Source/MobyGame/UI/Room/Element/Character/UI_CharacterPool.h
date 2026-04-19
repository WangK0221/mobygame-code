// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../../Core/UI_CoreBase.h"
#include "UI_CharacterPool.generated.h"

UCLASS()
class MOBYGAME_API UUI_CharacterPool : public UUI_CoreBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	class UUniformGridPanel *CharList;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_CharacterElement> UI_CharacterElementClass;

public:

	virtual void NativeConstruct();

	//??????????
	void InitCharacterPoolList(int32 InNumColumn);
};
