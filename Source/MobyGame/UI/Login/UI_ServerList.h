// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../Core/UI_CoreBase.h"
#include "../../MobyGameType.h"
#include "UI_ServerList.generated.h"

UCLASS()
class UUI_ServerList : public UUI_CoreBase
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_ServerSlot> SetverSlotClass;
	
	UPROPERTY(meta = (BindWidget))
	class UWrapBox *HallServerList;

	UPROPERTY(meta = (BindWidget))
	class UEditableTextBox *SearchServer;
	
	UPROPERTY(meta = (BindWidget))
	class UButton* ChinaButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* EuropeButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* AfricaButton;
public:

	virtual void NativeConstruct();

	virtual void NativeDestruct();

	UFUNCTION()
	void China();

	UFUNCTION()
	void Europe();

	UFUNCTION()
	void Africa();

	void AddSeverSlot(const FGateInfo &InInfo);

	void Clear();

	void InitServetList();

	void ClearPlayerList();

	UFUNCTION()
	void SearchServerFromList(const FText& Text);

	void CreateServerElement(FText NewTex);

	void SetChinaNetInfo(const TArray <FGateInfo>& InNetInfo);
protected:
	TArray<FGateInfo> ChinaNetInfo;

};
