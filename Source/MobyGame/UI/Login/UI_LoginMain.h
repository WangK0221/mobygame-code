// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../Core/UI_CoreBase.h"
#include "SimpleNetChannelType.h"
#include "UI_LoginMain.generated.h"

UCLASS()
class UUI_LoginMain : public UUI_MainBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	class UUI_Login* UI_Login;
	
	UPROPERTY(meta = (BindWidget))
	class UUI_Register *UI_Register;

	UPROPERTY(meta = (BindWidget))
	class UUI_ServerIn *UI_ServerIn;

	UPROPERTY(meta = (BindWidget))
	UUserWidget* UI_LinkWidget;

public:
	UUI_LoginMain(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct();

	virtual void NativeDestruct();

	void OpenMainUI();
	void CloseMainUI();

	void OpenLoginUI();
	void CloseLoginUI();

	void OpenRegisterUI();
	void CloseRegisterUI();

	void OpenServerUI();
	void CloseServerUI();

	void OpenServerList();
	void CloseServerList();

	UFUNCTION()
	void MainOutAnimationFinish();

	UFUNCTION()
	void LoginOutAnimationFinish();

	void AddSeverList(uint8 InType, const TArray<struct FGateInfo>& InNetInfo);

	void SignInGame();

protected:
	virtual void RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel);
	virtual void LinkServerInfo(ESimpleNetErrorType InType, const FString& InMsg);
};
