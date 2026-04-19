// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_PlayersInfo.h"
#include "../../Inventory/UI_InventorySlot.h"
#include "Components/HorizontalBox.h"
#include "MobyGame/Data/MisData.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "../../Inventory/UI_SimpleInventorySlot.h"
#include "../KillInfo/UI_KillInfo.h"
#include "../../Character/InfoPanel/Info/UI_CharacterIcon.h"
#include "MobyGame/MobyGamePlayerController.h"

UUI_PlayersInfo::UUI_PlayersInfo()
{
	PlayerID = INDEX_NONE;
}

void UUI_PlayersInfo::NativeConstruct()
{
	Super::NativeConstruct();

	if (AMobyGamePlayerController* InPlayerController = Cast<AMobyGamePlayerController>(GetWorld()->GetFirstPlayerController()))
	{
		InPlayerController->SkillInfoDelegate.BindUObject(this, &UUI_Bar::BindDelegate);
	}
}

void UUI_PlayersInfo::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);


}

void UUI_PlayersInfo::UpdateSlot(const FPlayerTeamNetPackage& TeamNetPackage)
{
	//??????Ľ??
	PlayerID = TeamNetPackage.PlayerInfo.PlayerID;
	CharacterIcon->SetBrushFromTexture(TeamNetPackage.PlayerInfo.PlayerIcon);
	LevelText->SetText(FText::FromString(FString::Printf(TEXT("%2d"), TeamNetPackage.PlayerInfo.CharacterLevel)));

	//??һ???Ϣ?Ľ??
	KillInfo->UpdateSlot(TeamNetPackage.PlayerInfo.KillInfo);

	//?????????
	int32 i = 0;
	CallSlotBreak<UUI_SimpleInventorySlot>([&](UUI_SimpleInventorySlot* InSlot)->bool
	{
		InSlot->SetSlotID(TeamNetPackage.SlotDataNetPackage.SlotIDs[i]);
		InSlot->UpdateSlot(&TeamNetPackage.SlotDataNetPackage.Slots[i]);
		i++;
		return true;
	});
}

void UUI_PlayersInfo::Die(float InDeathTime)
{
	CharacterIcon->Die(InDeathTime);
}

UPanelWidget* UUI_PlayersInfo::GetSlotArray()
{
	return SlotArrayInventory;
}
