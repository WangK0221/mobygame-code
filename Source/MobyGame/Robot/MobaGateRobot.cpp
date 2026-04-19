// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobaGateRobot.h"
#include "UObject/SimpleController.h"
#include "Protocols/HallProtocols.h"
#include "MobyNetDataStruct.h"

#if PLATFORM_WINDOWS
#pragma optimize("",off) 
#endif

FMobaGateRobot::FMobaGateRobot()
	:GateClient(NULL)
{

}

void FMobaGateRobot::Init(const FString& Host, const int32 Port)
{
	FSimpleNetGlobalInfo::Get()->Init();

	GateClient = FSimpleNetManage::CreateManage(ESimpleNetLinkState::LINKSTATE_CONNET, ESimpleSocketType::SIMPLESOCKETTYPE_TCP);

	GateClient->NetManageMsgDelegate.BindRaw(this, &FMobaGateRobot::LinkServerInfo);

	//??????????
	if (!GateClient->Init(Host, Port))
	{
		delete GateClient;
		GateClient = NULL;
	}

	//?󶨽?ܺ??
	GateClient->GetController()->RecvDelegate.AddLambda(
	[&](uint32 ProtocolNumber, FSimpleChannel* Channel)
	{
		RecvProtocol(ProtocolNumber, Channel);
	});
}

void FMobaGateRobot::Tick(float DeltaTime)
{
	if (GateClient)
	{
		GateClient->Tick(DeltaTime);
	}
}

void FMobaGateRobot::RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel)
{
	switch (ProtocolNumber)
	{
		case SP_UserDataResponses:
		{
			bool bSuccessful = false;
			SIMPLE_PROTOCOLS_RECEIVE(
				SP_UserDataResponses,
				bSuccessful,
				UserInfo.Avatar,
				UserInfo.UserName,
				UserInfo.UserID,
				UserInfo.Gold,
				UserInfo.RenzhaiGold);

			if (bSuccessful)
			{
				MatchRequests();
			}

			break;
		}
		case SP_MatchResponses:
		{
			FString XMLString;
			SIMPLE_PROTOCOLS_RECEIVE(SP_MatchResponses, XMLString)

			if (!XMLString.IsEmpty())
			{
				//???????׼?????
				ReadyRequests();
			}

			break;
		}
		case SP_ReadyResponses:
		{
			uint32 UserID = 0;
			SIMPLE_PROTOCOLS_RECEIVE(SP_ReadyResponses, UserID)
			if (UserID != 0)
			{

			}

			break;
		}
		case SP_CancelMatchResponses:
		{
			EMatchCancellationType MatchCancellationType = EMatchCancellationType::MC_INVALID;
			SIMPLE_PROTOCOLS_RECEIVE(SP_CancelMatchResponses, MatchCancellationType);
			
			break;
		}
		case SP_SelectCharacterResponses:
		{
			FSimpleAddr DSAddr;
			SIMPLE_PROTOCOLS_RECEIVE(SP_SelectCharacterResponses,DSAddr)

			if (true)
			{
				//ִ????
				SimpleDelegate.ExecuteIfBound();
			}
		}
	}
}

void FMobaGateRobot::UserDataRequests()
{
	if (GateClient)
	{
		SIMPLE_CLIENT_SEND(GateClient, SP_UserDataRequests, Account);
	}
}

void FMobaGateRobot::MatchRequests()
{
	if (GateClient)
	{
		EMobaMatchingRules Rules = EMobaMatchingRules::ONCE_VS_ONCE;
		SIMPLE_CLIENT_SEND(GateClient, SP_MatchRequests,UserInfo.UserID, Rules);
	}
}

void FMobaGateRobot::ReadyRequests()
{
	if (GateClient)
	{
		SIMPLE_CLIENT_SEND(GateClient, SP_ReadyRequests,UserInfo.UserID);
	}
}

void FMobaGateRobot::LinkServerInfo(ESimpleNetErrorType InType, const FString& InMsg)
{
	if (InType == ESimpleNetErrorType::HAND_SHAKE_SUCCESS)
	{
		//?????????
		UserDataRequests();
	}
}

void FMobaGateRobot::BindDelegate(FSimpleDelegate InSimpleDelegate)
{
	SimpleDelegate = InSimpleDelegate;
}

void FMobaGateRobot::Destroy()
{
	if (GateClient)
	{
		FSimpleNetManage::Destroy(GateClient);
	}
}

#if PLATFORM_WINDOWS
#pragma optimize("",on) 
#endif
