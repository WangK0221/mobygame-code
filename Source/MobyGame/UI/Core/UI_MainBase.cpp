// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_MainBase.h"
#include "MobyGame/MobyGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/SimpleController.h"
#include "MobyNetDataStruct.h"
#include "Protocols/HallProtocols.h"
#include "Protocols/ServerProtocols.h"
#include "ThreadManage.h"
#include "MobyGame/MobyGameMacro.h"
#include "MobyGame/MobyGameType.h"

#define LOCTEXT_NAMESPACE "UUI_MainBase"

UUI_MainBase::UUI_MainBase(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	
}

void UUI_MainBase::NativeConstruct()
{
	Super::NativeConstruct();

	MobyGameInstancePtr = GetWorld()->GetGameInstance<UMobyGameInstance>();
}

void UUI_MainBase::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

void UUI_MainBase::NativeDestruct()
{
	Super::NativeDestruct();

	if (MobyGameInstancePtr.IsValid())
	{
		if (MobyGameInstancePtr->GetClient())
		{
			MobyGameInstancePtr->GetClient()->GetController()->RecvDelegate.Remove(RecvDelegate);
			MobyGameInstancePtr->GetClient()->NetManageMsgDelegate.Unbind();
		}
	}
}

void UUI_MainBase::BindClientRcv()
{
	if (MobyGameInstancePtr.IsValid())
	{
		if (MobyGameInstancePtr->GetClient())
		{
			RecvDelegate = MobyGameInstancePtr->GetClient()->GetController()->RecvDelegate.AddLambda(
			[this](uint32 ProtocolNumber, FSimpleChannel* Channel)
			{
				this->RecvProtocol(ProtocolNumber, Channel);
			});

			//DS??????ȷ????
			MobyGameInstancePtr->GetClient()->NetManageMsgDelegate.BindUObject(this, &UUI_MainBase::LinkServerInfo);
		}
		else
		{
			//?һ???????????ɹ? ?ȴ?ameInstance?ȫ????????
			GThread::Get()->GetCoroutines().BindLambda(0.5f, [&]() { BindClientRcv(); });
		}
	}
}

void UUI_MainBase::RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel)
{
	switch (ProtocolNumber)
	{
		case SP_CancelMatchResponses:
		{
			EMatchCancellationType MatchCancellationType = EMatchCancellationType::MC_INVALID;
			SIMPLE_PROTOCOLS_RECEIVE(SP_CancelMatchResponses, MatchCancellationType);

			CancelMatchResponses(MatchCancellationType);

			break;
		}
		case SP_ForcedOffline:
		{
			EForcedServerExitType ForcedServerExitType = EForcedServerExitType::LOGIN_ANOTHER_CCOUNT;
			SIMPLE_PROTOCOLS_RECEIVE(SP_ForcedOffline, ForcedServerExitType);

			FText ContentTsxt;
			switch (ForcedServerExitType)
			{
				case EForcedServerExitType::LOGIN_ANOTHER_CCOUNT:
				{
					ContentTsxt = LOCTEXT("LOGIN_ANOTHER_CCOUNT", "Your account is logged in on another computer. Please make sure it is your account.");
					break;
				}
			}

			CreateWindows(
				LOCTEXT("ForcedOfflineButton", "Quit"),
				ContentTsxt,
				(uint8)EWindowsMsgProtocol::GAME_QUIT);

			break;
		}
	}
}

void UUI_MainBase::LinkServerInfo(ESimpleNetErrorType InType, const FString& InMsg)
{

}

void UUI_MainBase::CancelMatchResponses(EMatchCancellationType MatchCancellationType)
{
	if (MatchCancellationType == EMatchCancellationType::MC_ALL_PLAYERS_EXIT)
	{
		CreateWindows(
			LOCTEXT("ForcedOfflineButton", "Return Hall"),
			LOCTEXT("MC_ALL_PLAYERS_EXIT", "The room is closed. Please return to the lobby."),
			(uint8)EWindowsMsgProtocol::OPEN_HALL);
	}
}

#undef LOCTEXT_NAMESPACE