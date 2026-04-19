// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../Core/UI_CoreBase.h"
#include "UI_RecordDataPage.generated.h"
class UCheckBox;
/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_RecordDataPage : public UUI_CoreBase
{
	GENERATED_BODY()

	UPROPERTY(meta = (BindWidget))
	UCheckBox *TeamOutfitBox;

	UPROPERTY(meta = (BindWidget))
	UCheckBox *TeamOutPutBox;

	UPROPERTY(meta = (BindWidget))
	UCheckBox *TeamEconomicsBox;

	UPROPERTY(meta = (BindWidget))
	UCheckBox *TeamDeathBox;

	UPROPERTY(meta = (BindWidget))
	class UUI_Array *UIWidgetArray;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_LineInfo> LineInfoClass;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_PlayerEquipment> PlayerEquipmentClass;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_TeamEconomics> TeamEconomicsClass;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_TeamDeath> TeamDeathClass;
	
public:
	virtual void NativeConstruct();

	void ShowOneCheckBox(UCheckBox *CheckBoxType);

	UFUNCTION()
	void OpenTeamOutfit(bool IsClicked);

	UFUNCTION()
	void OpenTeamOutPut(bool IsClicked);

	UFUNCTION()
	void OpenTeamEconomics(bool IsClicked);

	UFUNCTION()
	void OpenTeamDeath(bool IsClicked);

	void OpenWidgetArray();
	void CloseWidgetArray();

private:

	TArray<UCheckBox*> CheckArray;
};
