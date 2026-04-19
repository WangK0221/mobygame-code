// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_RecordElement.h"
#include "Components/SizeBox.h"
#include "Components/Button.h"
#include "../UI_RecordDataPage.h"


void UUI_RecordElement::NativeConstruct()
{
	Super::NativeConstruct();

	if (MoreInfoButton)
	{
		MoreInfoButton->OnReleased.AddDynamic(this, &UUI_RecordElement::OpenMoreInfo);
	}
}

void UUI_RecordElement::OpenMoreInfo()
{
	if (BoxList)
	{
		if (BoxList->GetChildrenCount() == 0 && RecordDataPageClass)
		{
			UUI_RecordDataPage *NewRecordData = CreateWidget<UUI_RecordDataPage>(GetWorld(), RecordDataPageClass);
			if (NewRecordData)
			{
				BoxList->AddChild(NewRecordData);
			}
		}
		else
		{
			BoxList->ClearChildren();
		}
	}
}
