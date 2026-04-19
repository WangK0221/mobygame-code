// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_HallMain.h"
#include "Mis/UI_Bound.h"
#include "Chat/UI_HallChat.h"
#include "Components/Button.h"
#include "Animation/WidgetAnimation.h"
//#include "UI_GameSettings.h"
//#include "H_UI_Course.h"
#include "Game/UI_GameCount.h"
#include "EnterRoom/UI_WaitPeople.h"
#include "Mis/UI_Rune.h"
#include "Team/UI_Team.h"
#include "Components/CanvasPanelSlot.h"
//#include "StoneDefenceLib.h"
#include "Mis/UI_WidgetArray.h"
#include "Friend/UI_FriendList.h"
#include "Shopping/UI_Shopping.h"
#include "../Core/Unit.h"
#include "MobyGame/Hall/MobaGameHallPlayerController.h"
#include "../../MobyGameMacro.h"
#include "ThreadManage.h"
#include "../../MobyGameType.h"
#include "Protocols/HallProtocols.h"
#include "XmlParser.h"
#include "MobyGame/MobyGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/SimpleController.h"
#include "MobyNetDataStruct.h"

#define LOCTEXT_NAMESPACE "UUI_HallMain"

void UUI_HallMain::NativeConstruct()
{
	Super::NativeConstruct();

	UI_Bound->SetParents(this);
	UI_FriendList->SetParents(this);
//	UI_Chat->SetParents(this);
	UI_WidgetArray->SetParents(this);
	UI_GameCount->SetParents(this);
	UI_WaitPeople->SetParents(this);
	
	if (GetCurrentPlayerController<AMobaGameHallPlayerController>())
	{
		GetCurrentPlayerController<AMobaGameHallPlayerController>()->QuickMatchDelegate.BindUObject(this, &UUI_HallMain::CallQuickMatch);
	}

	OpenHallMain();

	BindClientRcv();

	GThread::Get()->GetCoroutines().BindLambda(0.3f, [&]()
	{ 
		if (MobyGameInstancePtr.IsValid())
		{
			if (!MobyGameInstancePtr->IsUserDatainitialized())
			{
				SIMPLE_CLIENT_SEND(
					MobyGameInstancePtr->GetClient(),
					SP_UserDataRequests,
					MobyGameInstancePtr->GetUserInfo().Account);
			}
		}
	});
}

void UUI_HallMain::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	BaseGeometry = MyGeometry;
}

void UUI_HallMain::NativeDestruct()
{
	Super::NativeDestruct();
}

void UUI_HallMain::OpenHallMain()
{
	PlayAnimation(GetNameWidgetAnimation(TEXT("HallMainIn")));
}

void UUI_HallMain::CloseHallMain()
{
	UWidgetAnimation *OutAnimation = GetNameWidgetAnimation(TEXT("HallMainOut"));

	if (OutAnimation)
	{
		FWidgetAnimationDynamicEvent WidgetAnimationDynamicEvent;
		WidgetAnimationDynamicEvent.BindDynamic(this, &UUI_HallMain::CloseHallMainAnimationFinish);
		UnbindFromAnimationFinished(OutAnimation, WidgetAnimationDynamicEvent);
		BindToAnimationFinished(OutAnimation, WidgetAnimationDynamicEvent);

		//if (!OutAnimation->OnAnimationFinished.Contains(this, TEXT("CloseHallMainAnimationFinish")))
		//{
		//	OutAnimation->BindToAnimationFinished(this,));
		//}
		//OutAnimation->UnbindFromAnimationFinished(this, FWidgetAnimationDynamicEvent::CreateUObject(this, &UUI_HallMain::CloseHallMainAnimationFinish));
		//OutAnimation->BindToAnimationFinished(this, FWidgetAnimationDynamicEvent::CreateUObject(this, &UUI_HallMain::CloseHallMainAnimationFinish));
		
		PlayAnimation(OutAnimation);

		UI_Bound->GetFriendButton()->SetIsEnabled(false);
	}
}

void UUI_HallMain::OpenFriendList()
{
	UWidgetAnimation *OutAnimation = GetNameWidgetAnimation(TEXT("FriendListIn"));

	if (OutAnimation)
	{
		FWidgetAnimationDynamicEvent WidgetAnimationDynamicEvent;
		WidgetAnimationDynamicEvent.BindDynamic(this, &UUI_HallMain::OpenFriendListAnimationFinish);
		UnbindFromAnimationFinished(OutAnimation, WidgetAnimationDynamicEvent);
		BindToAnimationFinished(OutAnimation, WidgetAnimationDynamicEvent);

		//OutAnimation->UnbindFromAnimationFinished(this, FWidgetAnimationDynamicEvent::CreateUObject(this, &UUI_HallMain::OpenFriendListAnimationFinish));
		//OutAnimation->BindToAnimationFinished(this, FWidgetAnimationDynamicEvent::CreateUObject(this, &UUI_HallMain::OpenFriendListAnimationFinish));

		//if (!OutAnimation->OnAnimationFinished.Contains(this, TEXT("OpenFriendListAnimationFinish")))
		//{
		//	OutAnimation->OnAnimationFinished.AddDynamic(this, &UUI_HallMain::OpenFriendListAnimationFinish);
		//}

		PlayAnimation(OutAnimation);

		UI_Bound->GetFriendButton()->SetIsEnabled(false);
	}
}

void UUI_HallMain::CloseFriendList()
{
	UWidgetAnimation *OutAnimation = GetNameWidgetAnimation(TEXT("FriendListOut"));

	if (OutAnimation)
	{
		//if (!OutAnimation->OnAnimationFinished.Contains(this, TEXT("CloseFriendListAnimationFinish")))
		//{
		//	OutAnimation->OnAnimationFinished.AddDynamic(this, &UUI_HallMain::CloseFriendListAnimationFinish);
		//}
		FWidgetAnimationDynamicEvent WidgetAnimationDynamicEvent;
		WidgetAnimationDynamicEvent.BindDynamic(this, &UUI_HallMain::CloseFriendListAnimationFinish);
		UnbindFromAnimationFinished(OutAnimation, WidgetAnimationDynamicEvent);
		BindToAnimationFinished(OutAnimation,WidgetAnimationDynamicEvent);

		PlayAnimation(OutAnimation);

		UI_Bound->GetFriendButton()->SetIsEnabled(false);
	}
}

void UUI_HallMain::WidgetArrayMove()
{
	PlayAnimation(GetNameWidgetAnimation(TEXT("WidgetArrayMove")));

	SetWidgetZOrder<UUI_WidgetArray, UCanvasPanelSlot>(UI_WidgetArray, 100);
}

void UUI_HallMain::WidgetArrayEnd()
{
	PlayAnimation(GetNameWidgetAnimation(TEXT("WidgetArrayStop")));

	SetWidgetZOrder<UUI_WidgetArray, UCanvasPanelSlot>(UI_WidgetArray, 1);
}

void UUI_HallMain::OpenWaitPeople()
{
	PlayAnimation(GetNameWidgetAnimation(TEXT("WaitPeopleIn")));
}

void UUI_HallMain::CloseWaitPeople()
{
	PlayAnimation(GetNameWidgetAnimation(TEXT("WaitPeopleOut")));
}

void UUI_HallMain::OpenGameCount()
{
	PlayAnimation(GetNameWidgetAnimation(TEXT("GameCountIn")));
}

void UUI_HallMain::CloseGameCount()
{
	PlayAnimation(GetNameWidgetAnimation(TEXT("GameCountOut")));
}

void UUI_HallMain::OpenWidgetArray()
{
	PlayAnimation(GetNameWidgetAnimation(TEXT("WidgetArrayIn")));
}

void UUI_HallMain::CloseWidgetArray()
{
	UWidgetAnimation *OutAnimation = GetNameWidgetAnimation(TEXT("WidgetArrayOut"));

	if (OutAnimation)
	{
		//if (!OutAnimation->OnAnimationFinished.Contains(this, TEXT("CloseWidgetArraAnimationFinish")))
		//{
		//	OutAnimation->OnAnimationFinished.AddDynamic(this, &UUI_HallMain::CloseWidgetArraAnimationFinish);
		//}

		FWidgetAnimationDynamicEvent WidgetAnimationDynamicEvent;
		WidgetAnimationDynamicEvent.BindDynamic(this, &UUI_HallMain::CloseWidgetArraAnimationFinish);
		UnbindFromAnimationFinished(OutAnimation, WidgetAnimationDynamicEvent);
		BindToAnimationFinished(OutAnimation, WidgetAnimationDynamicEvent);

		PlayAnimation(OutAnimation);
	}
}

void UUI_HallMain::CancelMatching()
{
	if (UMobyGameInstance* InMobaInstance = Cast<UMobyGameInstance>(GetGameInstance()))
	{
		SIMPLE_CLIENT_SEND(InMobaInstance->GetClient(),SP_CancelMatchRequests,
		InMobaInstance->GetUserInfo().UserID);
	}
}

void UUI_HallMain::CreateShoppings()
{
	R::CreateAssistWidget<UUI_Shopping,UUI_WidgetArray>(this,ShoppingClass, UI_WidgetArray);
}

void UUI_HallMain::CreateTurtorial()
{
//	R::CreateAssistWidget<UUI_Course, UUI_WidgetArray>(this, TurtorialClass, UI_WidgetArray);
}

void UUI_HallMain::CreateGameSettings()
{
//	R::CreateAssistWidget<UUI_GameSettings, UUI_WidgetArray>(this, GameSettingsClass, UI_WidgetArray);
}

void UUI_HallMain::CreateRune()
{
	R::CreateAssistWidget<UUI_Rune, UUI_WidgetArray>(this, RuneClass, UI_WidgetArray);
}

void UUI_HallMain::CreateTeam()
{
	R::CreateAssistWidget<UUI_SocialInteraction, UUI_WidgetArray>(this, TeamClass, UI_WidgetArray);
}

void UUI_HallMain::CreateChatWindow()
{
	R::CreateAssistWidget<UUI_HallChat, UUI_WidgetArray>(this, HallChatClass, UI_WidgetArray);
}

void UUI_HallMain::CreatePlayerDataPage()
{

}

void UUI_HallMain::ClosePlayerDataPage()
{

}


void UUI_HallMain::Ready()
{
	if (UMobyGameInstance* InMobaInstance = Cast<UMobyGameInstance>(GetGameInstance()))
	{
		SIMPLE_CLIENT_SEND(InMobaInstance->GetClient(),
			SP_ReadyRequests,
			InMobaInstance->GetUserInfo().UserID);
	}
}

void UUI_HallMain::CallQuickMatch()
{
	//if ((GetCurrentGameInstance<ULoginGameInstance>()))
	//{
	//	if (!GetCurrentGameInstance<ULoginGameInstance>()->IsMatching())
		{
			//????????Ҫƥ?????
			if (UMobyGameInstance* InMobaInstance = Cast<UMobyGameInstance>(GetGameInstance()))
			{
				EMobaMatchingRules Rules = EMobaMatchingRules::ONCE_VS_ONCE;
				SIMPLE_CLIENT_SEND(InMobaInstance->GetClient(),
					SP_MatchRequests, 
					InMobaInstance->GetUserInfo().UserID,
					Rules);
			}

			OpenGameCount();

			if (UI_GameCount)
			{
				UI_GameCount->InitGameCountTime();
			}

			if (UI_WaitPeople)
			{
				UI_WaitPeople->CountDown();
			}
		}
	//}
}

void UUI_HallMain::OpenFriendListAnimationFinish()
{
	UI_Bound->GetFriendButton()->SetIsEnabled(true);
}

void UUI_HallMain::CloseFriendListAnimationFinish()
{
	UI_Bound->GetFriendButton()->SetIsEnabled(true);
}

void UUI_HallMain::CloseWidgetArraAnimationFinish()
{
	if (UI_WidgetArray)
	{
		UI_WidgetArray->RemoveAllChild();
	}
}

void UUI_HallMain::CloseHallMainAnimationFinish()
{
	//if (GetCurrentGameInstance<ULoginGameInstance>())
	//{
	//	GetCurrentGameInstance<ULoginGameInstance>()->OpenSelectLevel();
	//}
}

bool UUI_HallMain::IsFriendListOpen()
{
	return UI_FriendList->GetVisibility() != ESlateVisibility::Hidden;
}

bool UUI_HallMain::IsWidgetArrayOpen()
{
	return UI_WidgetArray->IsWidgetArrayOpen();
}

void UUI_HallMain::RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel)
{
	Super::RecvProtocol(ProtocolNumber,Channel);

	switch (ProtocolNumber)
	{
		case SP_UserDataResponses:
		{
			if (MobyGameInstancePtr.IsValid())
			{
				bool bSuccessful = false;
				SIMPLE_PROTOCOLS_RECEIVE(
					SP_UserDataResponses,
					bSuccessful,
					MobyGameInstancePtr->GetUserInfo().Avatar,
					MobyGameInstancePtr->GetUserInfo().UserName,
					MobyGameInstancePtr->GetUserInfo().UserID,
					MobyGameInstancePtr->GetUserInfo().Gold,
					MobyGameInstancePtr->GetUserInfo().RenzhaiGold);

				//?????UI
				if (bSuccessful)
				{
					/////
					UI_Bound->InitUserInfo(MobyGameInstancePtr->GetUserInfo());
				}
			}

			break;
		}
		case SP_RegisteredPlayerResponses:
		{	
			bool bSuccessful = false;
			FString Msg;
			SIMPLE_PROTOCOLS_RECEIVE(SP_RegisteredPlayerResponses,bSuccessful,Msg);

			if (!bSuccessful)
			{

			}

			break;
		}
		case SP_MatchResponses:
		{
			FString XMLString;
			SIMPLE_PROTOCOLS_RECEIVE(SP_MatchResponses, XMLString)

			//
			TArray<FNetUserInfo> RedUserInfo;
			TArray<FNetUserInfo> BlueUserInfo;

			FXmlFile* XmlFile = new FXmlFile();
			XmlFile->LoadFile(XMLString, EConstructMethod::ConstructFromBuffer);

			if (FXmlNode* RootNode = XmlFile->GetRootNode())
			{
				const TArray<FXmlNode*> &ChildrenNodes = RootNode->GetChildrenNodes();
				for (auto &Tmp: ChildrenNodes)
				{
					ETeamType InTeam = (ETeamType)FCString::Atoi(*Tmp->GetAttribute(TEXT("Team")));
					FNetUserInfo *InMyTeam = nullptr;
					switch (InTeam)
					{
						case ETeamType::TEAM_RED:
						{
							RedUserInfo.Add(FNetUserInfo());
							InMyTeam = &RedUserInfo.Last();
							break;
						}
						case ETeamType::TEAM_BLUE:
						{
							BlueUserInfo.Add(FNetUserInfo());
							InMyTeam = &BlueUserInfo.Last();
							break;
						}
					}

					if (InMyTeam)
					{
						InMyTeam->Avatar = Tmp->GetAttribute(TEXT("Avatar"));
						InMyTeam->UserName = Tmp->GetAttribute(TEXT("UserName"));
						InMyTeam->UserID = FCString::Atoi(*Tmp->GetAttribute(TEXT("UserID")));
					}
				}
			}

			//?????
			if (UI_WaitPeople)
			{
				UI_WaitPeople->InitPeople(ETeamType::TEAM_BLUE, BlueUserInfo);
				UI_WaitPeople->InitPeople(ETeamType::TEAM_RED, RedUserInfo);

				//重置按键
				UI_WaitPeople->ResetWaitPeople();
			}
			
			OpenWaitPeople();

			if (UI_GameCount)
			{
				UI_GameCount->CloseTime();
			}

			CloseGameCount();

			delete XmlFile;
			XmlFile = NULL;

			break;
		}
		case SP_MatchRequestsFail:
		{
			EMatchResponseType MatchResponseType = EMatchResponseType::MR_SERVER_FULL;
			SIMPLE_PROTOCOLS_RECEIVE(SP_MatchRequestsFail, MatchResponseType);

			switch (MatchResponseType)
			{
				case EMatchResponseType::MR_SERVER_FULL:
				{
					WarningPrint(LOCTEXT("MC_SERVER_FULL", "The server room is full, please wait for a while before matching."));
					break;
				}
			}

			break;
		}
		case SP_SelectCharacterResponses:
		{
			FSimpleAddr DSAddr;
			SIMPLE_PROTOCOLS_RECEIVE(SP_SelectCharacterResponses, DSAddr);

			//?ת?һ????
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Green, TEXT("SelectCharacterMap"));
				
				FString DSAddrString = FSimpleNetManage::GetAddrString(DSAddr);

				UGameplayStatics::OpenLevel(GetWorld(),*DSAddrString);
			}

			break;
		}
		case SP_ReadyResponses:
		{
			uint32 UserID = 0;
			SIMPLE_PROTOCOLS_RECEIVE(SP_ReadyResponses, UserID)
			if (UserID != 0)
			{
				if (UI_WaitPeople)
				{
					UI_WaitPeople->InitPlayerIcon(UserID);
				}
			}
			else
			{
				if (GEngine)
				{
					GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, TEXT("UserID = 0"));
				}
			}

			break;
		}
	}
}

void UUI_HallMain::CancelMatchResponses(EMatchCancellationType MatchCancellationType)
{
	Super::CancelMatchResponses(MatchCancellationType);

	FText ButtonText = LOCTEXT("CancelMatch", "Sure");

	switch (MatchCancellationType)
	{
	case EMatchCancellationType::MC_INVALID:
		CreateWindows(ButtonText,
			LOCTEXT("MC_INVALID", "It doesn't make sense. Maybe something went wrong."),
			0);
		break;
	case EMatchCancellationType::MC_SERVER_FULL:
		CreateWindows(ButtonText,
			LOCTEXT("MC_SERVER_FULL", "The server room is full, please wait for a while before matching."),
			0);
		break;
	case EMatchCancellationType::MC_OTHER_PLAYERS_NOT_SURE:
		CreateWindows(ButtonText,
			LOCTEXT("MC_OTHER_PLAYERS_NOT_SURE", "Other players did not click OK."),
			0);
		break;
	case EMatchCancellationType::MC_TIME_OUT:
		CreateWindows(ButtonText,
			LOCTEXT("MC_TIME_OUT", "Matching time timeout."),
			0);
		break;
	case EMatchCancellationType::MC_PLAYER_EXIT:
		CreateWindows(ButtonText,
			LOCTEXT("MC_PLAYER_EXIT", "A player exits."),
			0);
		break;
	case EMatchCancellationType::MC_ROOM_CREATION_FAILED:
		CreateWindows(ButtonText,
			LOCTEXT("MC_ROOM_CREATION_FAILED", "Room creation failed."),
			0);
		break;
	}

	CloseWaitPeople();
	CloseGameCount();
}
#undef LOCTEXT_NAMESPACE