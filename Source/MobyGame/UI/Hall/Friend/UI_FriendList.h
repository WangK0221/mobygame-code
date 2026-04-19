// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../Core/UI_CoreBase.h"
//#include "LoginGameInstance.h"
#include "UI_FriendList.generated.h"


UCLASS()
class UUI_FriendList : public UUI_CoreBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	class UComboBoxString *SearchType;

	UPROPERTY(meta = (BindWidget))
	class UEditableTextBox *SearchPlayer;

	UPROPERTY(meta = (BindWidget))
	class UScrollBox *PlayerList;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_FirendElement> FirendElementClass;
public:

	virtual void NativeConstruct();

	virtual void NativeDestruct();

	UFUNCTION()
	void SearchPlayerFromList(const FText& Text);

	void InitFriendList();

	void ClearPlayerList();

//	void CreateFirendElement(NClientDataFromServer::FPlayerData PlayerData);
};
