// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MobyGame/UI/Core/UI_CoreBase.h"
#include "UI_Team.generated.h"

class UCheckBox;
/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_SocialInteraction : public UUI_CoreBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
		UCheckBox* Homepage;

	UPROPERTY(meta = (BindWidget))
		UCheckBox* HotNews;

	UPROPERTY(meta = (BindWidget))
		UCheckBox* FriendNews;
	
	UPROPERTY(meta = (BindWidget))
		UCheckBox* SelfNews;

	UPROPERTY(meta = (BindWidget))
		UCheckBox* Record;

	UPROPERTY(meta = (BindWidget))
		UCheckBox* Attributes;

	UPROPERTY(meta = (BindWidget))
		UCheckBox* leaveComments;

	UPROPERTY(meta = (BindWidget))
		class UUI_Array *UIWidgetArray;

	UPROPERTY(EditDefaultsOnly, Category = UI)
		TSubclassOf<class UUI_Homepage> HomepageClass;

	UPROPERTY(EditDefaultsOnly, Category = UI)
		TSubclassOf<class UUI_HotNews> HostNewsClass;

	UPROPERTY(EditDefaultsOnly, Category = UI)
		TSubclassOf<class UUI_FirendNews> FirendNewsClass;

	UPROPERTY(EditDefaultsOnly, Category = UI)
		TSubclassOf<class UUI_SelfNews> SelfNewsClass;

	UPROPERTY(EditDefaultsOnly, Category = UI)
		TSubclassOf<class UUI_Record> RecordClass;

	UPROPERTY(EditDefaultsOnly, Category = UI)
		TSubclassOf<class UUI_PlayerAttributes> PlayerAttributesClass;

	UPROPERTY(EditDefaultsOnly, Category = UI)
		TSubclassOf<class UUI_LeaveComments> LeaveCommentsClass;

public:
	virtual void NativeConstruct();

	void ShowOneCheckBox(UCheckBox *CheckBoxType);

	UFUNCTION()
	void CreateHomepageUI(bool ClickedWidget);
	UFUNCTION()
	void CreateHotNewsUI(bool ClickedWidget);
	UFUNCTION()
	void CreateFriendNewsUI(bool ClickedWidget);
	UFUNCTION()
	void CreateNewsUI(bool ClickedWidget);
	UFUNCTION()
	void CreateRecordUI(bool ClickedWidget);
	UFUNCTION()
	void CreateAttributesUI(bool ClickedWidget);
	UFUNCTION()
	void CreateleaveCommentsUI(bool ClickedWidget);

	void OpenWidgetArray();
	void CloseWidgetArray();

private:

	TArray<UCheckBox*> CheckArray;
};
