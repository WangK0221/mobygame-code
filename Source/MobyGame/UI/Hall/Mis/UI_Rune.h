// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../Core/UI_CoreBase.h"
#include "UI_Rune.generated.h"

class UUI_InventorySlot;
class UUniformGridPanel;

/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_Rune : public UUI_CoreBase
{
	GENERATED_BODY()

	UPROPERTY(meta = (BindWidget))
	UUniformGridPanel *InventoryList;
	
	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<UUserWidget> InventorySlotClass;
	
public:

	virtual void NativeConstruct();

	void InitInventory();
};
