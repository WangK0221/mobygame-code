// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../Core/UI_SlotElement.h"
#include "../Core/Interface/UI_TipInterface.h"
#include "UI_SimpleInventorySlot.generated.h"

class UImage;
class UTextBlock;
class UButton;
struct FSlotData;

/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_SimpleInventorySlot : public UUI_SlotElement, public IUI_TipInterface
{
	GENERATED_BODY()
	
	//??
	UPROPERTY(meta = (BindWidget))
	UTextBlock* SlotNumber;

public:
	virtual void NativeConstruct() override;

	void UpdateSlot(const FSlotData* InSlotData);

	virtual UWidget* GetTip();

	//??Slot
	virtual void ResetSlot()override;

	//??????Ʒ?????
	void UpdateNumber(int32 InSlotNumber);

private:
	FSlotData ClientSlotData;
};
