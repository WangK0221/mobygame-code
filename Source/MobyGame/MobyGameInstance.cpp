// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobyGameInstance.h"
#include "SimpleNetManage.h"
#include "ThreadManage.h"
#include "Global/SimpleNetGlobalInfo.h"
#include "Network/ClientObjectController.h"
#include "MobyGameMacro.h"
#include "Room/RoomPawn.h"
#include "MobyGame/Common/Tickable/MMOARPGTickable.h"

#if PLATFORM_WINDOWS
#pragma optimize("",off) 
#endif

UMobyGameInstance::UMobyGameInstance()
{
	MatchingRules = EMobaMatchingRules::ONCE_VS_ONCE;
}

#if WITH_EDITOR
void UMobyGameInstance::SimulateLinkServer()
{
	if (IsDSServerMap())//???? DS Map 
	{
		//?󶨴??
		MobaNetRobot.BindDelegate(FSimpleDelegate::CreateLambda(
		[&]()
		{
			//?ͻ???
			if (GetWorld()->GetFirstPlayerController())
			{
				if (ARoomPawn* InRoomPawn = Cast<ARoomPawn>(GetWorld()->GetFirstPlayerController()->GetPawn()))
				{
					InRoomPawn->RegistrationPlayerOnServer(GetUserInfo());
				}
			}
		}));

		if (GameCount == 0)
		{
			UserInfo.Account = TEXT("star01");
			MobaNetRobot.InitUser(UserInfo.Account);
			
			GameCount++;
		}
		else if (GameCount == 1)
		{
			UserInfo.Account = TEXT("star02");
			MobaNetRobot.InitUser(UserInfo.Account);

			GameCount = 0;
		}

		MobaNetRobot.InitGate(TEXT("127.0.0.1"), 11226);
	}
}

void UMobyGameInstance::TickSimulateLink(float DeltaTime)
{
	MobaNetRobot.Tick(DeltaTime);
}
#endif

void UMobyGameInstance::Init()
{
	Super::Init();

	FMMOARPGTickable::Get();
}

TStatId UMobyGameInstance::GetStatId() const
{
	return TStatId();
}

void UMobyGameInstance::ClearTeamInfo()
{
	TeamInfo.Empty();
}

void UMobyGameInstance::CloseNet()
{
	if (Client)
	{
		FSimpleNetManage::Destroy(Client);
		GThread::Get()->Destroy();

		Client = NULL;
	}

#if WITH_EDITOR
	MobaNetRobot.Destroy();
#endif
}

void UMobyGameInstance::Shutdown()
{
	Super::Shutdown();

	CloseNet();
}

FSimpleNetManage* UMobyGameInstance::CreateClient()
{
	if (!Client)
	{
		//2.?????????
		FSimpleNetGlobalInfo::Get()->Init();//???????ͨ??

		//3.???????
		Client = FSimpleNetManage::CreateManage(ESimpleNetLinkState::LINKSTATE_CONNET, ESimpleSocketType::SIMPLESOCKETTYPE_UDP);
		FSimpleChannel::SimpleControllerDelegate.BindLambda(
		[]()->UClass*
		{
			return UClientObjectController::StaticClass();
		});
	}
	
	return Client;
}

FSimpleNetManage* UMobyGameInstance::LinkServer(const FString& InIP, uint32 InPort)
{
	if (Client)
	{
		bool bLink = false;
		if (InIP.IsEmpty() || InPort == 0)
		{
			bLink = Client->Init();//???
		}
		else
		{
			bLink = Client->Init(InIP, InPort);//?????
		}

		//4.?????
		if (!bLink)
		{
			Client = NULL;
			//UE_LOG(LogDBServer, Error, TEXT("Server Init fail."));
		}
	}

	return Client;
}

FSimpleNetManage* UMobyGameInstance::GetClient() const
{
	if (!GetWorld()->IsNetMode(NM_DedicatedServer))
	{
#if WITH_EDITOR
		//?ͻ???obot
		if (IsDSServerMap())
		{
			return MobaNetRobot.GetClient();
		}
#endif
	}

	return Client;
}

bool UMobyGameInstance::IsAllowToNextMap() const
{
	if (!TeamInfo.Num())
	{
		return false;
	}

	for (const auto &Tmp : TeamInfo)
	{
		//???ڳ????Ҫѡ????
		if (Tmp.Value.CharacterID == INDEX_NONE)
		{
			return false;
		}
	}

	return true;
}

bool UMobyGameInstance::IsDSClientValid() const
{
	return GetClient() != NULL;
}

FMobaTeamInfo* UMobyGameInstance::FindMobaTeamInfo(int32 InUserID)
{
	return TeamInfo.Find(InUserID);
}

bool UMobyGameInstance::IsDSServerMap()const
{
	FString MapName = GetWorld()->GetMapName();

	return MapName.Contains(TEXT("SelectCharacterMap")) || MapName.Contains(TEXT("GardenMap"));
}

const FMobaTeamInfo* UMobyGameInstance::FindMobaTeamInfoByPlayerID(int32 InPlayerID) const
{
	return TeamInfo.Find(InPlayerID);
}

bool UMobyGameInstance::IsAllowTeams() const
{
	int32 Index = 0;

	//????? 1v1 ?ô2
	//????? 3v3 ?ô6
	//????? 5v5 ?ô5
	switch (MatchingRules)
	{
		case ONCE_VS_ONCE:
		{
			Index = 2;
			break;
		}
		case FIVE_VS_FIVE:
		{
			Index = 10;
			break;
		}
		case THREE_VS_THREE:
		{
			Index = 6;
			break;
		}
	}

	return TeamInfo.Num() % Index == 0 && TeamInfo.Num() <= Index;
}

bool UMobyGameInstance::IsAllowCharacterTeams() const
{
	for (auto &Tmp : TeamInfo)
	{
		if (Tmp.Value.CharacterID == INDEX_NONE)
		{
			return false;
		}
	}

	return true;
}

void UMobyGameInstance::AddUserToTeamInfo(const FNetUserInfo& InUserInfo)
{
	int32 InUserID = InUserInfo.UserID;
	if (!TeamInfo.Contains(InUserID))
	{
		TeamInfo.Add(InUserID, FMobaTeamInfo());

		TeamInfo[InUserID].Team = (ETeamType)(TeamInfo.Num() % 2);
		TeamInfo[InUserID].UserInfo = InUserInfo;
	}
	else
	{
		check(0);//????ԭ? ???????ӵ???????????û??ͨ??Ҳ?????????????Ҫ?ϸ??顣
	}
}

FNetUserInfo& UMobyGameInstance::GetUserInfo()
{
	//?ͻ???
#if WITH_EDITOR
	if (IsDSServerMap())
	{
		return MobaNetRobot.GetUserInfo();
	}

#endif
	return UserInfo;
}

void UMobyGameInstance::Tick(float DeltaTime)
{
	if (GetWorld())
	{
		if (Client)
		{
			Client->Tick(DeltaTime);
		}
	}
}

void UMobyGameInstance::ClearRoomID()
{
	RoomID = FGuid();
}

bool UMobyGameInstance::IsUserDatainitialized() const
{
	return UserInfo.UserID != 0;
}

#if PLATFORM_WINDOWS
#pragma optimize("",on) 
#endif
