// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "SimpleNetManage.h"

struct FMobaGateRobot
{
	friend struct FMobaNetRobot;

	FMobaGateRobot();

	void Init(const FString& Host, const int32 Port);
	void Destroy();

	void Tick(float DeltaTime);

	void RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel);

	void LinkServerInfo(ESimpleNetErrorType InType, const FString& InMsg);

	void BindDelegate(FSimpleDelegate InSimpleDelegate);

	//Э?
public:
	void UserDataRequests();
	void MatchRequests();
	void ReadyRequests();

private:
	FSimpleNetManage* GateClient;
	FString Account;

	FNetUserInfo UserInfo;

	FSimpleDelegate SimpleDelegate;
};
