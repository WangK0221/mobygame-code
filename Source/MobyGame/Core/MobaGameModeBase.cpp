// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobaGameModeBase.h"
#include "MobyGame/MobyGameInstance.h"
#include "MobyGame/MobyGameMacro.h"
#include "Protocols/ServerProtocols.h"
#include "ThreadManage.h"
#include "UObject/SimpleController.h"
#include "Kismet/GameplayStatics.h"
#include "MobyGame/Common/MethodUnit.h"
#include "Kismet/KismetSystemLibrary.h"
#include "GameFramework/GameSession.h"

AMobaGameModeBase::AMobaGameModeBase()
{

}

void AMobaGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	if (UMobyGameInstance* InGameInstance = GetWorld()->GetGameInstance<UMobyGameInstance>())
	{
		if (!InGameInstance->IsDSClientValid())
		{
			//?DS????ϴ???һ?????ػ????Ŀͻ??????
			InGameInstance->CreateClient();

#if WITH_EDITOR
			InGameInstance->LinkServer("127.0.0.1", 11675);
#else
			InGameInstance->LinkServer();
#endif
		}

		//DS??????ȷ????
		InGameInstance->GetClient()->NetManageMsgDelegate.BindUObject(this, &AMobaGameModeBase::LinkServerInfo);
	
		//?󶨷???????
		BindClientRcv();
	}
}

void AMobaGameModeBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	//结束
	if (UMobyGameInstance* InGameInstance = GetGameInstance<UMobyGameInstance>())
	{
		if (InGameInstance->GetClient() && InGameInstance->GetClient()->GetController())
		{
			InGameInstance->GetClient()->GetController()->RecvDelegate.Remove(RecvDelegate);
			InGameInstance->GetClient()->NetManageMsgDelegate.Unbind();
		}
	}
}

// Called every frame
void AMobaGameModeBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AMobaGameModeBase::LinkServerInfo(ESimpleNetErrorType InType, const FString& InMsg)
{

}

void AMobaGameModeBase::BindClientRcv()
{
	if (UMobyGameInstance* InGameInstance = GetGameInstance<UMobyGameInstance>())
	{
		if (InGameInstance->GetClient() && InGameInstance->GetClient()->GetController())
		{
			RecvDelegate = InGameInstance->GetClient()->GetController()->RecvDelegate.AddLambda(
			[&](uint32 ProtocolNumber, FSimpleChannel* Channel)
			{
				this->RecvProtocol(ProtocolNumber, Channel);
			});
		}
	}
}

void AMobaGameModeBase::QuitGame()
{
	EndMatch();

	//关闭分布式服务器
	if (UMobyGameInstance* InGameInstance = GetGameInstance<UMobyGameInstance>())
	{
		InGameInstance->CloseNet();
	}

#if !WITH_EDITOR
	//强制退出
	FPlatformMisc::RequestExit(true);
#endif
}

void AMobaGameModeBase::RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel)
{
	switch (ProtocolNumber)
	{
		case SP_AllPlayerCheckOutResponse:
		{
			bool AllPlayerCheckOutResponse = false;
			SIMPLE_PROTOCOLS_RECEIVE(SP_AllPlayerCheckOutResponse, AllPlayerCheckOutResponse);

			if (AllPlayerCheckOutResponse)
			{
				UE_LOG(LogTemp, Log, TEXT("[SP_AllPlayerCheckOutResponse] Success We started resetting the room."));
			}

			QuitGame();

			break;
		}
	}
}

void AMobaGameModeBase::AllPlayerCheckOutRequests()
{
	if (UMobyGameInstance* InGameInstance = GetGameInstance<UMobyGameInstance>())
	{
		FGuid InRoomID = InGameInstance->GetRoomID();

		//????????֤????
		SEND_DATA(SP_AllPlayerCheckOutRequests,InRoomID);

		InGameInstance->ClearRoomID();//???ID
		InGameInstance->ClearTeamInfo();//?????Ϣ

		UE_LOG(LogTemp, Log, TEXT("[AllPlayerCheckOutRequests] Clear room."));
	}
}
