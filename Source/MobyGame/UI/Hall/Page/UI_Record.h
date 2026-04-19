// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ScrollBox.h"
#include "UI_Record.generated.h"

/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_Record : public UUI_CoreBase
{
	GENERATED_BODY()

	UPROPERTY(meta = (BindWidget))
	UScrollBox *BoxList;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_RecordElement> RecordElementClass;

public:
	virtual void NativeConstruct();

	 void CreateAndAddRecordElement();

};
