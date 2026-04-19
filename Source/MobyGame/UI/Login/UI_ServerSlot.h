// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../Core/UI_CoreBase.h"
#include "Components/TextBlock.h"
#include "SimpleNetChannelType.h"
#include "UI_ServerSlot.generated.h"

UCLASS()
class UUI_ServerSlot : public UUI_CoreBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	class UButton *ServerSlotButton;

	UPROPERTY(meta = (BindWidget))
	UTextBlock *ServerName;

public:

	//UI_ServerSlot();

	virtual void NativeConstruct();

	virtual void NativeDestruct();

	void InitServerSlot(FText CurrentServerName);

	UFUNCTION()
	void SelectServer();

	FORCEINLINE int32 GetServerID() {return ServetID;}

	void SetServerName(int32 NewID, FString MyName) {ServetID = NewID; ServerName->SetText(FText::FromString(MyName));}
	void SetServerAddr(const FSimpleAddr& InAddr);
private:
	int32 ServetID;
	FSimpleAddr Addr;
};

