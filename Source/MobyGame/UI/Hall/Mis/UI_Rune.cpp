// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_Rune.h"
//#include "UI_EquipmentSlot.h"
#include "UI_InventorySlot.h"
#include "Components/UniformGridSlot.h"
#include "Components/UniformGridPanel.h"
#include "Blueprint/UserWidget.h"

void UUI_Rune::NativeConstruct()
{
	Super::NativeConstruct();

	InitInventory();
}

void UUI_Rune::InitInventory()
{
	if (InventoryList)
	{
		for (int32 i = 0; i < 2; i++)
		{
			for (int32 j = 0; j < 40; j++)
			{
				if (InventorySlotClass)
				{
					if (UUserWidget* InInventorySlot = CreateWidget<UUserWidget>(GetWorld(), InventorySlotClass))
					{
						if (UUniformGridSlot* InUniformGridPanel = Cast<UUniformGridSlot>(InventoryList->AddChild(InInventorySlot)))
						{
							InUniformGridPanel->SetHorizontalAlignment(HAlign_Fill);

							InUniformGridPanel->SetRow(j);
							InUniformGridPanel->SetColumn(i);
						}
					}
				}
			}
		}
	}
}
