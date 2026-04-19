// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
//#include "StoneDefenceIIType.h"
#include "../../../Core/UI_CoreBase.h"
#include "UI_FirendElement.generated.h"

UCLASS()
class MOBYGAME_API UUI_FirendElement : public UUI_CoreBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	class UButton *ChatButton;

	UPROPERTY(meta = (BindWidget))
	class UButton *AddAndSubtracFirendButton;

	UPROPERTY(meta = (BindWidget))
	class UImage *PlayerImage;

	UPROPERTY(meta = (BindWidget))
	class UImage *OnlineState;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock *PlayerName;

public:

	virtual void NativeConstruct();

	virtual void NativeDestruct();

	//void InitFirendElement(NClientDataFromServer::FPlayerData PlayerData);

	UFUNCTION()
	void ClickedChat();

	UFUNCTION()
	void AddAndSubtracFirend();
};
