// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../Core/UI_Bar.h"
#include "UI_Inventory.generated.h"

class UUniformGridPanel;
class UUI_InventorySlot;
class UPanelWidget;

/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_Inventory : public UUI_Bar
{
	GENERATED_BODY()

	UPROPERTY(meta = (BindWidget))
	UUniformGridPanel *SlotArrayInventory;

	UPROPERTY(EditDefaultsOnly,Category = UI)
	TSubclassOf<UUI_InventorySlot> InventorySlotClass;

protected:
	virtual void NativeConstruct() override;

	virtual void LayoutSlot(const TArray<int32>& InKeys);

	virtual UPanelWidget* GetSlotArray();
};
