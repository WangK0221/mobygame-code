// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "GameInstanceNetWorkMethod.h"
#include "MobyGame/MobyGameInstance.h"
#include "UObject/SimpleController.h"

namespace GameInstanceNetWorkMethod
{
	UMobyGameInstance* GetGameInstance(UWorld* InWorld)
	{
		return InWorld->GetGameInstance<UMobyGameInstance>();
	}

	//void UnBindServerDelegate(
	//	UWorld* InWorld,
	//	TMap<ELinkServerType, FDelegateHandle>& RecvDelegates)
	//{
	//	for (auto& Tmp : RecvDelegates)
	//	{
	//		if (auto InClient = GetClient(InWorld, Tmp.Key))
	//		{
	//			if (InClient->GetController())
	//			{
	//				InClient->GetController()->RecvDelegate.Remove(Tmp.Value);
	//			}
	//		}
	//	}
	//}

	FSimpleNetManage* LinkServer(UWorld* InWorld)
	{
		if (auto GameInstance = GetGameInstance(InWorld))
		{
			return GameInstance->LinkServer();
		}

		return NULL;
	}

	FSimpleNetManage* LinkServer(UWorld* InWorld, const TCHAR* InIP, uint32 InPort)
	{
		if (auto GameInstance = GetGameInstance(InWorld))
		{
			return GameInstance->LinkServer(InIP, InPort);
		}

		return NULL;
	}

	bool CreateClient(UWorld* InWorld)
	{
		if (auto GameInstance = GetGameInstance(InWorld))
		{
			return GameInstance->CreateClient() != NULL;
		}

		return false;
	}

	FSimpleNetManage* GetClient(UWorld* InWorld)
	{
		if (auto GameInstance = GetGameInstance(InWorld))
		{
			return GameInstance->GetClient();
		}

		return NULL;
	}

	void BindClientRcv(
		FSimpleNetManage* InClient,
		FDelegateHandle& OutRecvDelegates,
		TFunction<void(uint32, FSimpleChannel*)> InRecvProtocolFun)
	{
		if (InClient->GetController())
		{
			OutRecvDelegates = InClient->GetController()->RecvDelegate.AddLambda(InRecvProtocolFun);
		}
		else
		{
			check(0);
		}
	}

	FSimpleNetManage* BindLinkManageAndLinkServer(
		UWorld* InWorld,
		TFunction<void(ESimpleNetErrorType, const FString&)> InFun)
	{
		//?????ͻ???ink
		if (CreateClient(InWorld))
		{
			//?????ͻ???
			if (auto Client = GetClient(InWorld))
			{
				Client->NetManageMsgDelegate.BindLambda(InFun);

				return Client;
			}
		}

		return NULL;
	}

	FSimpleNetManage* BindLinkManageAndLinkServer(
		UWorld* InWorld,
		const TCHAR* InIP,
		uint32 InPort,
		TFunction<void(ESimpleNetErrorType, const FString&)> InFun)
	{
		//?????ͻ???ink
		if (CreateClient(InWorld))
		{
			//?????ͻ???
			if (auto Client = GetClient(InWorld))
			{
				Client->NetManageMsgDelegate.BindLambda(InFun);

				return Client;
			}
		}

		return NULL;
	}

	void UnBindServerDelegate(
		UWorld* InWorld,
		FDelegateHandle& RecvDelegates)
	{
		if (auto InClient = GetClient(InWorld))
		{
			if (InClient->GetController())
			{
				InClient->GetController()->RecvDelegate.Remove(RecvDelegates);
			}
		}
	}
}

