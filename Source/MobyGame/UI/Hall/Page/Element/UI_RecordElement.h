// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../../Core/UI_CoreBase.h"
#include "UI_RecordElement.generated.h"

class UButton;
class USizeBox;
/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_RecordElement : public UUI_CoreBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	USizeBox *BoxList;

	UPROPERTY(meta = (BindWidget))
	UButton *MoreInfoButton;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_RecordDataPage> RecordDataPageClass;
	
public:
	virtual void NativeConstruct();

	UFUNCTION()
	void OpenMoreInfo();
};
