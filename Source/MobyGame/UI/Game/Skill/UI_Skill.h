// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../Core/UI_Bar.h"
#include "UI_Skill.generated.h"

class UHorizontalBox;
class UUI_SkillSlot;
class UPanelWidget;
/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_Skill : public UUI_Bar
{
	GENERATED_BODY()

	UPROPERTY(meta = (BindWidget))
	UHorizontalBox* SlotArray;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<UUI_SkillSlot> InventorySlotClass;

public:
	virtual void NativeConstruct() override;

	virtual void LayoutSlot(const TArray<int32> &InKeys);

	virtual UPanelWidget* GetSlotArray();

protected:
	virtual void BindDelegate();
};
