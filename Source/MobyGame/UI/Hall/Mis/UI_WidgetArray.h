// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI_Array.h"
#include "UI_WidgetArray.generated.h"


UCLASS()
class MOBYGAME_API UUI_WidgetArray : public UUI_Array
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	class UButton *CloseButton;
	
public:
	virtual void NativeConstruct();

	virtual void NativeDestruct();

	UFUNCTION()
	void Close();

protected:
	virtual void WidgetMoveBegin();

	virtual void WidgetMoveEnd();
};
