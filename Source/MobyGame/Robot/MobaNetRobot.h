// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MobaGateRobot.h"

struct FMobaNetRobot
{
	FMobaNetRobot();

	void Destroy();

	void InitUser(const FString& InAccount);

	void InitGate(const FString& Host, const int32 Port);

	void Tick(float DeltaTime);

	void BindDelegate(FSimpleDelegate InSimpleDelegate);

	FNetUserInfo& GetUserInfo();
	FSimpleNetManage* GetClient() const;

private:
	FMobaGateRobot GateRobot;
};
