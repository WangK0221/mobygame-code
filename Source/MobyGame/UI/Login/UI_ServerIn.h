// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../Core/UI_CoreBase.h"
#include "../../MobyGameType.h"
#include "SimpleNetChannelType.h"
#include "UI_ServerIn.generated.h"

enum ESimpleNetErrorType;

UCLASS()
class UUI_ServerIn : public UUI_CoreBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	class UUI_ServerList *UI_ServerList;

	UPROPERTY(meta = (BindWidget))
	class UButton *EnterHallButton;

	UPROPERTY(meta = (BindWidget))
	class UButton *ServerListButton;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock *ServerName;

public:

	virtual void NativeConstruct();

	virtual void NativeDestruct();

	void OpenServerList();
	void CloseServerList();

	void SetServerName(FText NewServerName);

	void AddSeverList(uint8 InType,const TArray<FGateInfo> &InNetInfo);

	UFUNCTION()
	void EnterHall();//????????

	UFUNCTION()
	void SelectServerSlot();

	UFUNCTION()
	void ServerListOutAnimationFinish();

	void SetCurrentAddr(const FSimpleAddr &InCurrentAddr);

protected:
	virtual void RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel);

	UFUNCTION()
	virtual void LinkServerInfo(ESimpleNetErrorType InType, const FString& InMsg);

	void BindClientRcv();
private:
	FSimpleAddr CurrentAddr;

	FDelegateHandle RecvDelegate;
};
