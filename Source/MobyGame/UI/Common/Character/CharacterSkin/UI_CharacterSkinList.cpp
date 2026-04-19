// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_CharacterSkinList.h"
#include "Components/CanvasPanel.h"
#include "Components/Button.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/VerticalBoxSlot.h"

UUI_CharacterSkinList::UUI_CharacterSkinList(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	ImageSize = FVector2D(250.f, 450.f);
	bDownIt = false;
}

void UUI_CharacterSkinList::NativeConstruct()
{
	Super::NativeConstruct();

	SkinButton->OnClicked.AddDynamic(this, &UUI_CharacterSkinList::OnPressed);
	SkinButton->OnReleased.AddDynamic(this, &UUI_CharacterSkinList::OnReleased);
}

void UUI_CharacterSkinList::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	
	LocalSize = MyGeometry.GetLocalSize();
}

void UUI_CharacterSkinList::Append(TArray<UWidget*> MySlot)
{
	UPanelSlot * m_PanelSlot = nullptr;
	if (SkinPanel)
	{
		for (UWidget* TmpSlot: MySlot)
		{
			UCanvasPanelSlot *NewCanvasPanel = Cast<UCanvasPanelSlot>(SkinPanel->AddChild(TmpSlot));

			if (NewCanvasPanel)
			{
				//?????
				NewCanvasPanel->SetSize(ImageSize);

				FVector2D NewSize = FVector2D(0.f, ImageSize.Y / 2);
				UCanvasPanelSlot *ThisCanvasPanel = Cast<UCanvasPanelSlot>(Slot);

				if (ThisCanvasPanel)
				{
					//????Ƭ????λ?
					FVector2D m_Size = ThisCanvasPanel->GetSize() - NewSize;

					//FVector2D(SkinPanel->GetChildrenCount() * 100 λ?
					//m_Size.Y / 4) 100???
					NewCanvasPanel->SetPosition(FVector2D(SkinPanel->GetChildrenCount() * 100, m_Size.Y / 4));

					//??????
					Postion.Add(FVector2D(SkinPanel->GetChildrenCount() * 100, m_Size.Y / 4));

					m_PanelSlot = NewCanvasPanel;

					SetID(NewCanvasPanel);

					//DownEvent(TmpSlot);
				}
			}
		}
	}
}

void UUI_CharacterSkinList::Clear()
{
	if (SkinPanel)
	{
		SkinPanel->ClearChildren();
	}
}

int32 UUI_CharacterSkinList::Num()
{
	if (SkinPanel)
	{
		return SkinPanel->GetChildrenCount();
	}

	return INDEX_NONE;
}

void UUI_CharacterSkinList::OnPressed()
{
	bDownIt = true;
}

void UUI_CharacterSkinList::OnReleased()
{
	bDownIt = false;
}

void UUI_CharacterSkinList::SetID(class UCanvasPanelSlot *CanvasPanelSlot)
{
	if (CanvasPanelSlot)
	{
		CanvasPanelSlot->SetZOrder(SkinPanel->GetChildrenCount());									//????????
		int32 SlotIndex = SkinPanel->GetChildIndex(CanvasPanelSlot->Content);						//MySlot?Slots??????

		if (SlotIndex != INDEX_NONE)
		{
			int32 DistanceIndex = (SkinPanel->GetChildrenCount() - 1) - SlotIndex;	//???

			//??λ? ??м䵽??󣬱??????????м?
			for (int32 i = (SlotIndex + 1); i <= (SkinPanel->GetChildrenCount() - 1); i++)
			{
				Cast<UCanvasPanelSlot>(SkinPanel->GetSlots()[i])->SetZOrder(DistanceIndex - i);
			}

			//?????
			for (int32 i = 0; i <= (SlotIndex - 1); i++)
			{
				Cast<UCanvasPanelSlot>(SkinPanel->GetSlots()[i])->SetZOrder(i);
			}
		}
	}
}

bool UUI_CharacterSkinList::IsCurrentPage()
{
	if (SkinPanel)
	{
		int32 PanelSlotIndex = INDEX_NONE;
		for (int32 i = 0; i< SkinPanel->GetChildrenCount(); i++)
		{
			UCanvasPanelSlot *NewCanvasPanel = Cast<UCanvasPanelSlot>(SkinPanel->GetSlots()[i]);
			if (NewCanvasPanel)
			{
				if (NewCanvasPanel->GetZOrder() == (SkinPanel->GetChildrenCount() - 1))
				{
					PanelSlotIndex = i;
					break;
				}	
			}
		}

		if (PanelSlotIndex == (SkinPanel->GetChildrenCount() - 1) || PanelSlotIndex == 0)
		{
			return true;
		}
	}

	return false;
}

FReply UUI_CharacterSkinList::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseMove(InGeometry, InMouseEvent);

	//if (bDownIt)
	//{

	//if (!IsCurrentPage())
	//{
		if (SkinPanel && SkinPanel->GetChildrenCount() > 1 && Postion.Num())
		{
			//????????
			TArray<FVector2D> TmpPos;

			for (int32 i = 0; i < SkinPanel->GetChildrenCount(); i++)
			{
				UCanvasPanelSlot *NewCanvasPanel = Cast<UCanvasPanelSlot>(SkinPanel->GetSlots()[i]);
				if (NewCanvasPanel)
				{
					FVector2D NewPos = NewCanvasPanel->GetPosition() + InMouseEvent.GetCursorDelta();
					NewPos.Y = NewCanvasPanel->GetPosition().Y;
					TmpPos.Add(NewPos);
					NewCanvasPanel->SetPosition(NewPos);
				}

			}
		}
	//}

	return FReply::Handled();
}

void UUI_CharacterSkinList::DownEvent(UWidget *MySlot)
{
	Postion[SkinPanel->GetChildIndex(MySlot)] = FVector2D::ZeroVector;
}

UPanelSlot *UUI_CharacterSkinList::ContainSlot(UWidget *MySlot)
{
	UPanelSlot *IsSueess = NULL;

	if (SkinPanel)
	{
		for (UPanelSlot* PanSKin: SkinPanel->GetSlots())
		{
			if (MySlot->Slot == PanSKin)
			{
				IsSueess = PanSKin;
				break;
			}	
		}
	}

	return IsSueess;
}
