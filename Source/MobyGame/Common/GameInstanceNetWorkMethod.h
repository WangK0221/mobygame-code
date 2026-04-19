// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "SimpleNetChannelType.h"
#include "UObject/Core/SimpleNetObject.h"

namespace GameInstanceNetWorkMethod
{
	FSimpleNetManage* BindLinkManageAndLinkServer(
		UWorld* InWorld,
		const TCHAR* InIP,
		uint32 InPort,
		TFunction<void(ESimpleNetErrorType, const FString&)> InFun);

	FSimpleNetManage* BindLinkManageAndLinkServer(
		UWorld* InWorld,
		TFunction<void(ESimpleNetErrorType, const FString&)> InFun);

	void BindClientRcv(
		FSimpleNetManage* InClient,
		FDelegateHandle& OutRecvDelegates,
		TFunction<void(uint32, FSimpleChannel*)> InRecvProtocolFun);

	////
	void UnBindServerDelegate(
		UWorld* InWorld,
		FDelegateHandle& RecvDelegates);
}
