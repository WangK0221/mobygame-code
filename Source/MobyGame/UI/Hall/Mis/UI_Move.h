// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../Core/UI_CoreBase.h"
#include "UI_Move.generated.h"

//??ƶ?UI
UCLASS()
class MOBYGAME_API UUI_Move : public UUI_CoreBase
{
	GENERATED_BODY()

	UPROPERTY()
	FVector2D Offset;

	UPROPERTY()
	bool IsMove;
public:
	virtual void NativeConstruct();

protected:
	virtual void WidgetMoveBegin(){}

	virtual void WidgetMoveEnd(){}
protected:
	virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);
	virtual	FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);
};
