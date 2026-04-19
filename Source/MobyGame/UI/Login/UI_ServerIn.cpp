// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_ServerIn.h"
#include "Components/Button.h"
#include "Animation/WidgetAnimation.h"
#include "UI_ServerList.h"
#include "Components/TextBlock.h"
#include "UI_LoginMain.h"
#include "../../Login/MobaLoginPawn.h"
#include "ThreadManage.h"
#include "../../MobyGameMacro.h"
#include "Kismet/GameplayStatics.h"

#define LOCTEXT_NAMESPACE "UUI_ServerIn"

void UUI_ServerIn::BindClientRcv()
{
	if (UMobyGameInstance* InGameInstance = Cast<UMobyGameInstance>(GetWorld()->GetGameInstance()))
	{
		if (InGameInstance->GetClient())
		{
			RecvDelegate = InGameInstance->GetClient()->GetController()->RecvDelegate.AddLambda([this](uint32 ProtocolNumber, FSimpleChannel* Channel)
			{
				this->RecvProtocol(ProtocolNumber, Channel);
			});

			InGameInstance->GetClient()->NetManageMsgDelegate.BindUObject(this, &UUI_ServerIn::LinkServerInfo);
		}
		else
		{
			GThread::Get()->GetCoroutines().BindLambda(0.5f, [&]() { BindClientRcv(); });
		}
	}
}

void UUI_ServerIn::NativeConstruct()
{
	Super::NativeConstruct();

	UI_ServerList->SetParents(this);

	EnterHallButton->OnReleased.AddDynamic(this, &UUI_ServerIn::EnterHall);
	ServerListButton->OnReleased.AddDynamic(this, &UUI_ServerIn::SelectServerSlot);
}

void UUI_ServerIn::NativeDestruct()
{
	Super::NativeDestruct();

	if (UMobyGameInstance* InGameInstance = Cast<UMobyGameInstance>(GetWorld()->GetGameInstance()))
	{
		if(InGameInstance->GetClient())
		{
			InGameInstance->GetClient()->GetController()->RecvDelegate.Remove(RecvDelegate);
		}
	}	
}

void UUI_ServerIn::EnterHall()
{
	if (UMobyGameInstance* InGameInstance = Cast<UMobyGameInstance>(GetWorld()->GetGameInstance()))
	{
		if (InGameInstance->GetClient())
		{
			if (CurrentAddr.IP != 0 && CurrentAddr.Port != 0)
			{
				//?????
				if (InGameInstance->GetClient()->Init(CurrentAddr.IP, CurrentAddr.Port))
				{
					BindClientRcv();
				}
			}
			else
			{

			}
		}
	}
}

void UUI_ServerIn::SelectServerSlot()
{
	if (UI_ServerList)
	{
		if (UI_ServerList->GetVisibility() == ESlateVisibility::Hidden)
		{
			OpenServerList();
		}
		else
		{
			CloseServerList();
		}
	}	
}

void UUI_ServerIn::OpenServerList()
{
	PlayAnimation(GetNameWidgetAnimation(TEXT("ServerListIn")));

	if (UI_ServerList)
	{
		UI_ServerList->InitServetList();
	}
}

void UUI_ServerIn::CloseServerList()
{
	UWidgetAnimation *OutAnimation = GetNameWidgetAnimation(TEXT("ServerListOut"));

	if (OutAnimation /*&& !OutAnimation->OnAnimationFinished.Contains(this, TEXT("ServerListOutAnimationFinish"))*/)
	{
		FWidgetAnimationDynamicEvent WidgetAnimationDynamicEvent;
		WidgetAnimationDynamicEvent.BindDynamic(this, &UUI_ServerIn::ServerListOutAnimationFinish);
		UnbindFromAnimationFinished(OutAnimation, WidgetAnimationDynamicEvent);
		BindToAnimationFinished(OutAnimation, WidgetAnimationDynamicEvent);

	//	OutAnimation->OnAnimationFinished.AddDynamic(this, &UUI_ServerIn::ServerListOutAnimationFinish);
	}
		
;
	PlayAnimation(OutAnimation);
}

void UUI_ServerIn::SetServerName(FText NewServerName)
{
	ServerName->SetText(NewServerName);
}

void UUI_ServerIn::AddSeverList(uint8 InType, const TArray<FGateInfo>& InNetInfo)
{
	switch (InType)
	{
	case 0:
		UI_ServerList->SetChinaNetInfo(InNetInfo);
		break;
	}
}

void UUI_ServerIn::ServerListOutAnimationFinish()
{
	if (UI_ServerList)
	{
		UI_ServerList->Clear();
	}
}

void UUI_ServerIn::SetCurrentAddr(const FSimpleAddr& InCurrentAddr)
{
	CurrentAddr = InCurrentAddr;
}

void UUI_ServerIn::RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel)
{
	switch (ProtocolNumber)
	{
		case SP_LoginHallSuccess:
		{
			GetParents<UUI_LoginMain>()->CloseMainUI();

			GThread::GetCoroutines().BindLambda(1.f,[&]()
			{
				UGameplayStatics::OpenLevel(GetWorld(),TEXT("Hell_PlayerHallMap"));
			});

			SetVisibility(ESlateVisibility::Collapsed);

			LogPrint(LOCTEXT("SP_LoginHallSuccess", "Login Hall Success!"));
			break;
		}
		case SP_LoginHallFailed:
		{
			ErrorPrint(LOCTEXT("SP_LoginHallFailed", "Login Hall Failed!"));
			break;
		}
	}
}

void UUI_ServerIn::LinkServerInfo(ESimpleNetErrorType InType, const FString& InMsg)
{
	if (InType == ESimpleNetErrorType::HAND_SHAKE_SUCCESS)
	{
		if (UMobyGameInstance* InGameInstance = Cast<UMobyGameInstance>(GetWorld()->GetGameInstance()))
		{
			FString VerificationCode = "xXXXXx";
			SEND_DATA(SP_LoginHall, VerificationCode)
		}
	}
}

#undef LOCTEXT_NAMESPACE