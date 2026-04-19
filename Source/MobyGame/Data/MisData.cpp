// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MisData.h"
#include "../Table/CharacterAttribute.h"

FPlayerLocation::FPlayerLocation()
	:CharacterID(INDEX_NONE)
	,Location(FVector::ZeroVector)
{

}

FSlotData::FSlotData()
{
	Reset();
}

FPlayerInfoNetPackage::FPlayerInfoNetPackage()
	:DeathTime(0.f)
{

}

void FSlotData::Reset()
{
	bCancelBuy = true;
	SlotID = INDEX_NONE;
	SlotICO = NULL;
	CD = 0.f;
	Number = INDEX_NONE;
}

FKillNetPackage::FKillNetPackage()
	:KillType(EKillType::KILL)
	,KillerIcon(NULL)
	,KilledIcon(NULL)
{

}

FSkillUpNetPackage::FSkillUpNetPackage()
	:Lv(INDEX_NONE)
	, SlotID(INDEX_NONE)
	, bHidAllSlot(false)
	, bEnableCurrentSlot(true)
{

}
