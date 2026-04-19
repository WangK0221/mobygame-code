// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_Record.h"
#include "Element/UI_RecordElement.h"

void UUI_Record::NativeConstruct()
{
	Super::NativeConstruct();
}

void UUI_Record::CreateAndAddRecordElement()
{
	UUI_RecordElement *NewRecord = RecordElementClass != NULL ? CreateWidget<UUI_RecordElement>(GetWorld(), RecordElementClass) : NULL;

	if (NewRecord && BoxList)
	{
		BoxList->AddChild(NewRecord);
	}
}
