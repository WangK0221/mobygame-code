// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI_Move.h"
#include "UI_Array.generated.h"


UCLASS()
class MOBYGAME_API UUI_Array : public UUI_Move
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	class UBorder *Array;
	
public:
	virtual void NativeConstruct();

	virtual void NativeDestruct();

	bool AddChildIn(UWidget *SlotWidget);

	void RemoveAllChild();

	bool IsWidgetArrayOpen();

	FORCEINLINE class UBorder *GetArray() {return Array;}

	UWidget* GetArrayChild();

};
