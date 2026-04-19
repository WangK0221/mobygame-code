// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_RecordDataPage.h"
#include "../Mis/UI_Array.h"
#include "Element/DetailedInformation/UI_LineInfo.h"
#include "Element/DetailedInformation/UI_PlayerEquipment.h"
#include "UI_TeamDeath.h"
#include "Components/CheckBox.h"

void UUI_RecordDataPage::NativeConstruct()
{
	Super::NativeConstruct();

	if (TeamOutfitBox)
	{
		TeamOutfitBox->OnCheckStateChanged.AddDynamic(this, &UUI_RecordDataPage::OpenTeamOutfit);
		CheckArray.Add(TeamOutfitBox);
	}
	if (TeamOutPutBox)
	{
		TeamOutPutBox->OnCheckStateChanged.AddDynamic(this, &UUI_RecordDataPage::OpenTeamOutPut);
		CheckArray.Add(TeamOutPutBox);
	}
	if (TeamEconomicsBox)
	{
		TeamEconomicsBox->OnCheckStateChanged.AddDynamic(this, &UUI_RecordDataPage::OpenTeamEconomics);
		CheckArray.Add(TeamEconomicsBox);
	}
	if (TeamDeathBox)
	{
		TeamDeathBox->OnCheckStateChanged.AddDynamic(this, &UUI_RecordDataPage::OpenTeamDeath);
		CheckArray.Add(TeamDeathBox);
	}

	ShowOneCheckBox(TeamOutfitBox);

	OpenTeamOutfit(false);
}

void UUI_RecordDataPage::ShowOneCheckBox(UCheckBox *CheckBoxType)
{
	for (UCheckBox *NewClick : CheckArray)
	{
		if (NewClick == CheckBoxType)
		{
			NewClick->SetCheckedState(ECheckBoxState::Checked);
		}
		else
		{
			NewClick->SetCheckedState(ECheckBoxState::Unchecked);
		}
	}
}

void UUI_RecordDataPage::OpenTeamOutfit(bool IsClicked)
{
//	R::CreateAssistWidget<UUI_PlayerEquipment, UUI_Array>(this, PlayerEquipmentClass, UIWidgetArray);
	ShowOneCheckBox(TeamOutfitBox);
}

void UUI_RecordDataPage::OpenTeamOutPut(bool IsClicked)
{
//	R::CreateAssistWidget<UUI_LineInfo, UUI_Array>(this, LineInfoClass, UIWidgetArray);
	ShowOneCheckBox(TeamOutPutBox);
}

void UUI_RecordDataPage::OpenTeamEconomics(bool IsClicked)
{
//	R::CreateAssistWidget<UUI_TeamEconomics, UUI_Array>(this, TeamEconomicsClass, UIWidgetArray);
	ShowOneCheckBox(TeamEconomicsBox);
}

void UUI_RecordDataPage::OpenTeamDeath(bool IsClicked)
{
//	R::CreateAssistWidget<UUI_TeamDeath, UUI_Array>(this, TeamDeathClass, UIWidgetArray);
	ShowOneCheckBox(TeamDeathBox);
}

void UUI_RecordDataPage::OpenWidgetArray()
{

}

void UUI_RecordDataPage::CloseWidgetArray()
{

}
