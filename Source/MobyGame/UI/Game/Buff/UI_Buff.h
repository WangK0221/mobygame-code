// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../Core/UI_Info.h"
#include "UI_Buff.generated.h"

class UWrapBox;
class UUI_BuffSlot;
/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_Buff : public UUI_Info
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	UWrapBox* Buf;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<UUI_BuffSlot> BuffSlotClass;

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = UI)
	FVector2D BuffSlotIconSize;

public:
	UUI_Buff();

	virtual UPanelWidget* GetSlotArray();

	virtual void NativeConstruct() override;

	void UpdateCD(int64 InPlayerID, int32 InSlotID, float InMaxCD);

	void UpdateCD(int32 InSlotID, float InMaxCD);

	void RemoveCD(int64 InPlayerID, int32 InSlotID);

	void Clear();
};
