// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_Inventory.h"
#include "Components/UniformGridSlot.h"
#include "Components/UniformGridPanel.h"
#include "UI_InventorySlot.h"
#include "Components/StaticMeshComponent.h"
#include "Blueprint/DragDropOperation.h"
#include "MobyGame/MobyGamePlayerState.h"
#include "ThreadManage.h"
#include "MobyGame/MobyGamePlayerController.h"

void UUI_Inventory::NativeConstruct()
{
	Super::NativeConstruct();

	if (AMobyGamePlayerController* InPlayerController = Cast<AMobyGamePlayerController>(GetWorld()->GetFirstPlayerController()))
	{
		InPlayerController->InventoryDelegate.BindUObject(this, &UUI_Bar::BindDelegate);
	}
}

void UUI_Inventory::LayoutSlot(const TArray<int32>& InKeys)
{
	if (!SlotArrayInventory->GetChildrenCount())
	{
		if (InventorySlotClass)
		{
			if (AMobyGamePlayerState* InPlayerState = GetPlayerState())
			{
				int32 RowNumber = 2;
				int32 ColumNumber = 3;

				for (int32 MyRow = 0; MyRow < RowNumber; MyRow++)
				{
					for (int32 MyColum = 0; MyColum < ColumNumber; MyColum++)
					{
						if (UUI_InventorySlot* SlotWidget = CreateWidget<UUI_InventorySlot>(GetWorld(), InventorySlotClass))
						{
							if (UUniformGridSlot* GridSlot = SlotArrayInventory->AddChildToUniformGrid(SlotWidget))
							{
								GridSlot->SetColumn(MyColum);
								GridSlot->SetRow(MyRow);
								GridSlot->SetHorizontalAlignment(EHorizontalAlignment::HAlign_Fill);
								GridSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Fill);
							}
							SlotWidget->SetSlotID(InKeys[MyRow * ColumNumber + MyColum]);
							//Update
							SlotWidget->UpdateSlot();
						}
					}
				}
			}
		}
	}
}

UPanelWidget* UUI_Inventory::GetSlotArray()
{
	return SlotArrayInventory;
}
