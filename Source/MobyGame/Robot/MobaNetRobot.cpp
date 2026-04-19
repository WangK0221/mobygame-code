// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobaNetRobot.h"

FMobaNetRobot::FMobaNetRobot()
{
}

void FMobaNetRobot::InitUser(const FString &InAccount)
{
	GateRobot.Account = InAccount;
}

void FMobaNetRobot::InitGate(const FString& Host, const int32 Port)
{
	GateRobot.Init(Host, Port);
}

void FMobaNetRobot::Tick(float DeltaTime)
{
	GateRobot.Tick(DeltaTime);
}

FNetUserInfo& FMobaNetRobot::GetUserInfo()
{
	return GateRobot.UserInfo;
}

FSimpleNetManage* FMobaNetRobot::GetClient() const
{
	return GateRobot.GateClient;
}

void FMobaNetRobot::BindDelegate(FSimpleDelegate InSimpleDelegate)
{
	GateRobot.BindDelegate(InSimpleDelegate);
}

void FMobaNetRobot::Destroy()
{
	GateRobot.Destroy();
}
