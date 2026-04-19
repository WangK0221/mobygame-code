// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_Move.h"
#include "Components/CanvasPanelSlot.h"

void UUI_Move::NativeConstruct()
{
	Super::NativeConstruct();

	Offset = FVector2D::ZeroVector;
	IsMove = false;
}

FReply UUI_Move::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	FReply Reply = FReply::Handled();

	if (HasMouseCapture())
	{
		if (GetParents())
		{
			FVector2D NewOffsetA = GetParents()->GetGeometry().AbsoluteToLocal(InMouseEvent.GetScreenSpacePosition()) - Offset;
			FVector2D NewOffsetB = GetParents()->GetGeometry().GetLocalSize() - GetDesiredSize();

			UCanvasPanelSlot* NewPanelSlot = Cast<UCanvasPanelSlot>(Slot);
			if (NewPanelSlot)
			{
				NewPanelSlot->SetPosition(FVector2D(FMath::Clamp(NewOffsetA.X, 0.f, NewOffsetB.X), FMath::Clamp(NewOffsetA.Y, 0.f, NewOffsetB.Y)));
			}
		}
		
		Reply.CaptureMouse(GetCachedWidget().ToSharedRef());
	}
	return Reply;
}

FReply UUI_Move::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	FReply Reply = FReply::Handled();
	Offset = InGeometry.AbsoluteToLocal(InMouseEvent.GetScreenSpacePosition());

	if (Offset.Y <= 32)
	{
		Reply.CaptureMouse(this->GetCachedWidget().ToSharedRef());

		WidgetMoveBegin();

		IsMove = true;
	}	
	else
	{
		Reply.ReleaseMouseCapture();
	}
		
	return Reply;
}

FReply UUI_Move::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	FReply Reply = FReply::Handled();
	Reply.ReleaseMouseCapture();

	if (IsMove)
	{
		WidgetMoveEnd();
		IsMove = false;
	}
	
	return Reply;
}
