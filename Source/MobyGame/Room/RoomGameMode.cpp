// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "RoomGameMode.h"
#include "RoomPlayerController.h"
#include "RoomPawn.h"
#include "RoomHUD.h"
#include "RoomGameState.h"
#include "MobyGame/MobyGameInstance.h"
#include "MobyGame/MobyGameMacro.h"
#include "Protocols/ServerProtocols.h"
#include "ThreadManage.h"
#include "UObject/SimpleController.h"

ARoomGameMode::ARoomGameMode()
{
	//bUseSeamlessTravel = true;

	DefaultPawnClass = ARoomPawn::StaticClass();
	HUDClass = ARoomHUD::StaticClass();
	PlayerControllerClass = ARoomPlayerController::StaticClass();
	GameStateClass = ARoomGameState::StaticClass();
}

void ARoomGameMode::BeginPlay()
{
	//???RoomID
	if (UMobyGameInstance *InGameInstance = GetWorld()->GetGameInstance<UMobyGameInstance>())
	{
		FGuid RoomID;
		FString GUIDString;
		if (FParse::Value(FCommandLine::Get(), TEXT("-RoomID="), GUIDString))
		{
			FGuid::Parse(GUIDString, RoomID);

			InGameInstance->SetRoomID(RoomID);
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to get room ID."));
		}
	}

	Super::BeginPlay();
}

void ARoomGameMode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

// Called every frame
void ARoomGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

//???????
void ARoomGameMode::IdentityReplicationRequests()
{
	if (UMobyGameInstance* InGameInstance = GetWorld()->GetGameInstance<UMobyGameInstance>())
	{
		FGuid RoomID = InGameInstance->GetRoomID();

		FString IP;
		uint32 Port = 0;

		//???IP
		FSimpleNetManage::GetLocalIPAndPort(IP, Port);

		//??????
		if (GetWorld() && GetWorld()->GetNetDriver())
		{
			if (TSharedPtr<const FInternetAddr> BindAddr = GetWorld()->GetNetDriver()->GetLocalAddr())
			{
				//77771
				FString PortString = FString::FromInt(BindAddr->GetPort());
				PortString.RemoveFromStart(TEXT("1"));

				Port = FCString::Atoi(*PortString);
			}
		}

		UE_LOG(LogTemp, Log, TEXT("IdentityReplicationRequests IP=%s,Port=%i,RoomID=%s"), *IP, Port, *RoomID.ToString());

		//????????֤????
		SEND_DATA(SP_DSServerIdentityRegistrationRequests, IP, Port, RoomID);
	}
}

void ARoomGameMode::LinkServerInfo(ESimpleNetErrorType InType, const FString& InMsg)
{
	Super::LinkServerInfo(InType, InMsg);

	switch (InType)
	{
		case HAND_SHAKE_SUCCESS://???ɹ? ??ӳɹ?
		{
			IdentityReplicationRequests();
			break;
		}
	}
}

void ARoomGameMode::RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel)
{
	Super::RecvProtocol(ProtocolNumber, Channel);

	switch (ProtocolNumber)
	{
		case SP_DSServerIdentityRegistrationResponse:
		{
			SIMPLE_PROTOCOLS_RECEIVE(SP_DSServerIdentityRegistrationResponse);

			UE_LOG(LogTemp, Log, TEXT("[SP_DSServerIdentityRegistrationResponse] login was successful."));
			break;
		}
		case SP_GameServerInitializationRequests:
		{
			EMobaMatchingRules MatchingRules = EMobaMatchingRules::ONCE_VS_ONCE;
			FGuid InRoomID;
			SIMPLE_PROTOCOLS_RECEIVE(SP_GameServerInitializationRequests,InRoomID,MatchingRules);

			if (InRoomID.IsValid())
			{
				if (UMobyGameInstance* InGameInstance = GetWorld()->GetGameInstance<UMobyGameInstance>())
				{
					InGameInstance->SetRoomID(InRoomID);
					InGameInstance->SetMatchingRules(MatchingRules);

					IdentityReplicationRequests();

					UE_LOG(LogTemp, Log, TEXT("[SP_GameServerInitializationRequests] Initialization succeeded."));
				}
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("[SP_GameServerInitializationRequests] RoomID error."));
			}

			break;
		}
		case SP_GameServerInitializationResponse:
		{
			bool bGameServerInitialization = false;
			SIMPLE_PROTOCOLS_RECEIVE(SP_GameServerInitializationResponse, bGameServerInitialization);

			if (bGameServerInitialization)
			{
				if (ARoomGameState *InGameInstance = GetWorld()->GetGameState<ARoomGameState>())
				{
					InGameInstance->StartCountDown();

					StartMatch();

					UE_LOG(LogTemp, Log, TEXT("[SP_GameServerInitializationResponse] Start countdown."));
				}
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("[SP_GameServerInitializationResponse] Countdown failed."));
			}

			break;
		}
	}
}
