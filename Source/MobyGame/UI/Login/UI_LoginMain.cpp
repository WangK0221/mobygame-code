// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_LoginMain.h"
#include "UI_Register.h"
#include "UI_Login.h"
#include "UI_ServerIn.h"
#include "Components/Button.h"
#include "Animation/WidgetAnimation.h"
#include "../../MobyGameInstance.h"
#include "SimpleNetManage.h"
#include "../../MobyGameType.h"
#include "ThreadManage.h"
#include "Protocols/LoginProtocols.h"

#define LOCTEXT_NAMESPACE "UUI_LoginMain"

UUI_LoginMain::UUI_LoginMain(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{

}

void UUI_LoginMain::NativeConstruct()
{
	Super::NativeConstruct();

	UI_Login->SetParents(this);
	UI_Register->SetParents(this);
	UI_ServerIn->SetParents(this);
	
	OpenMainUI();

	if (MobyGameInstancePtr.IsValid())
	{
		//???ǴӴ??????ر??????????
		MobyGameInstancePtr->CloseNet();

		//?????ͻ???
		MobyGameInstancePtr->CreateClient();

		//??ӷ???
		MobyGameInstancePtr->LinkServer();

		BindClientRcv();
	}
}

void UUI_LoginMain::NativeDestruct()
{
	Super::NativeDestruct();

}

void UUI_LoginMain::OpenMainUI()
{
	PlayAnimation(GetNameWidgetAnimation(TEXT("MainIn")));
}

void UUI_LoginMain::CloseMainUI()
{
	UWidgetAnimation *OutAnimation = GetNameWidgetAnimation(TEXT("MainOut"));

	if (OutAnimation)
	{
		//if (!OutAnimation->OnAnimationFinished.Contains(this, TEXT("MainOutAnimationFinish")))
		//{
		//	OutAnimation->OnAnimationFinished.AddDynamic(this, &UUI_LoginMain::MainOutAnimationFinish);
		//}

		FWidgetAnimationDynamicEvent WidgetAnimationDynamicEvent;
		WidgetAnimationDynamicEvent.BindDynamic(this, &UUI_LoginMain::MainOutAnimationFinish);
		UnbindFromAnimationFinished(OutAnimation, WidgetAnimationDynamicEvent);
		BindToAnimationFinished(OutAnimation, WidgetAnimationDynamicEvent);

		PlayAnimation(OutAnimation);
	}
}

void UUI_LoginMain::OpenLoginUI()
{
	PlayAnimation(GetNameWidgetAnimation(TEXT("LoginIn")));
}

void UUI_LoginMain::CloseLoginUI()
{
	UWidgetAnimation *OutAnimation = GetNameWidgetAnimation(TEXT("LoginOut"));

	if (OutAnimation)
	{
		//if (!OutAnimation->OnAnimationFinished.Contains(this, TEXT("LoginOutAnimationFinish")))
		//{
		//	OutAnimation->OnAnimationFinished.AddDynamic(this, &UUI_LoginMain::LoginOutAnimationFinish);
		//}

		FWidgetAnimationDynamicEvent WidgetAnimationDynamicEvent;
		WidgetAnimationDynamicEvent.BindDynamic(this, &UUI_LoginMain::LoginOutAnimationFinish);
		UnbindFromAnimationFinished(OutAnimation, WidgetAnimationDynamicEvent);
		BindToAnimationFinished(OutAnimation, WidgetAnimationDynamicEvent);

		PlayAnimation(OutAnimation);
	}
}

void UUI_LoginMain::OpenRegisterUI()
{
	PlayAnimation(GetNameWidgetAnimation(TEXT("BlurIn")));
}

void UUI_LoginMain::CloseRegisterUI()
{
	PlayAnimation(GetNameWidgetAnimation(TEXT("BlurOut")));
}

void UUI_LoginMain::OpenServerUI()
{
	PlayAnimation(GetNameWidgetAnimation(TEXT("ServerMainIn")));
}

void UUI_LoginMain::CloseServerUI()
{
	PlayAnimation(GetNameWidgetAnimation(TEXT("ServerMainOut")));
}

void UUI_LoginMain::OpenServerList()
{

}

void UUI_LoginMain::CloseServerList()
{

}

void UUI_LoginMain::MainOutAnimationFinish()
{
	//????
	//ULoginGameInstance *LoginGameInstance = GetWorld()->GetGameInstance<ULoginGameInstance>();
	//if (LoginGameInstance)
	//{
	//	LoginGameInstance->OpenHallLevel();
	//}
}

void UUI_LoginMain::LoginOutAnimationFinish()
{
	OpenServerUI();
}

void UUI_LoginMain::AddSeverList(uint8 InType, const TArray<struct FGateInfo>& InNetInfo)
{
	UI_ServerIn->AddSeverList(InType, InNetInfo);
}

void UUI_LoginMain::SignInGame()
{
	if (UI_Login)
	{
		FString AccountString = UI_Login->GetAccountString();
		FString PasswordString = UI_Login->GetPasswordString();

		SEND_DATA(SP_Login, AccountString, PasswordString)
	}
}

void UUI_LoginMain::LinkServerInfo(ESimpleNetErrorType InType, const FString& InMsg)
{
	Super::LinkServerInfo(InType, InMsg);

	if (InType == ESimpleNetErrorType::HAND_SHAKE_SUCCESS)
	{
		UI_LinkWidget->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UUI_LoginMain::RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel)
{
	Super::RecvProtocol(ProtocolNumber, Channel);

	switch (ProtocolNumber)
	{
		case SP_LoginSuccess:
		{
			TArray<FGateInfo> GateInfos;

			SIMPLE_PROTOCOLS_RECEIVE(SP_LoginSuccess, GateInfos);

			if (GateInfos.Num() > 0)
			{
				//?????????б?
				AddSeverList(0, GateInfos);

				//????????Ϣ?֤,ͨ???????????̬
				CloseLoginUI();

				UI_Login->EncryptionToLocal(FPaths::ProjectDir() / TEXT("User"));

				//?رյ?ǰ???????׼??????????
				if (MobyGameInstancePtr.IsValid())
				{
					MobyGameInstancePtr->GetUserInfo().Account = UI_Login->GetAccountString();

					if (MobyGameInstancePtr->GetClient())
					{
						MobyGameInstancePtr->GetClient()->Close();
					}
				}

				LogPrint(LOCTEXT("SP_LoginSuccess", "Login Success!"));
			}
		
			break;
		}
		case SP_LoginFailed:
		{
			UI_Login->LoginMsg(TEXT("Login failed~"));

			WarningPrint(LOCTEXT("SP_LoginFailed", "Login failed~"));
			break;
		}
		case SP_Unregistered:
		{
			UI_Login->LoginMsg(TEXT("unregistered~"));

			WarningPrint(LOCTEXT("SP_Unregistered", "unregistered~"));
			break;
		}
		case SP_WrongPassword:
		{
			UI_Login->LoginMsg(TEXT("Wrong password~"));
			
			WarningPrint(LOCTEXT("SP_WrongPassword", "Wrong password~"));
			
			break;
		}
	}
}
#undef LOCTEXT_NAMESPACE