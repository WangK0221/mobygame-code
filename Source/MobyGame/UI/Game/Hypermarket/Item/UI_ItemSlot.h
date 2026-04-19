// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../Core/UI_ItemBase.h"
#include "UI_ItemSlot.generated.h"

/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_ItemSlot : public UUI_ItemBase
{
	GENERATED_BODY()
	
public:
	UUI_ItemSlot(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;

	virtual void OnClickedWidget();

	void UpdateGlod(int32 InNewGlod);

	int32 GetGold();

private:
	int32 Glod;
};
