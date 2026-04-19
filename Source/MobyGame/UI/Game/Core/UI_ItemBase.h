// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../Inventory/Drop/UI_NativeOnDrop.h"
#include "UI_ItemBase.generated.h"

class UImage;
class UButton;
struct FSlotTable;
/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_ItemBase : public UUI_NativeOnDrop 
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	UImage* ItemIcon;

	UPROPERTY(meta = (BindWidget))
	UButton* ItemButton;

protected:
	virtual void NativeConstruct() override;

public:
	void SetIcon(UTexture2D* InIcon2D);

	UFUNCTION(BlueprintCallable)
	virtual void OnClickedWidget();

	void SetItemID(int32 InID);

	virtual void UpdateSlot(const FSlotTable* InTable);

	UButton* GetItemButton();

public:
	FORCEINLINE int32 GetItemID() const { return ItemID; }

private:
	int32 ItemID;
};
