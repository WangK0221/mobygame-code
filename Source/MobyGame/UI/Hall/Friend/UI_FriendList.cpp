// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_FriendList.h"
#include "Element/UI_FirendElement.h"
#include "Components/ScrollBox.h"
#include "Components/EditableTextBox.h"
#include "Components/ComboBoxString.h"

void UUI_FriendList::NativeConstruct()
{
	Super::NativeConstruct();

	SearchPlayer->OnTextChanged.AddDynamic(this, &UUI_FriendList::SearchPlayerFromList);

	InitFriendList();
}

void UUI_FriendList::NativeDestruct()
{
	Super::NativeDestruct();

	ClearPlayerList();
}

void UUI_FriendList::SearchPlayerFromList(const FText& Text)
{
	ClearPlayerList();

	if (Text.ToString() == "")
	{
		InitFriendList();
	}
	else
	{
		//for (NClientDataFromServer::FPlayerData m_PlayerData : GetCurrentGameInstance<ULoginGameInstance>()->SearchPlayerByName(Text))
		//{
		//	CreateFirendElement(m_PlayerData);
		//}
	}
}

void UUI_FriendList::InitFriendList()
{
	//if (GetCurrentGameInstance<ULoginGameInstance>())
	//{
	//	for (NClientDataFromServer::FPlayerData m_PlayerData : GetCurrentGameInstance<ULoginGameInstance>()->GetPlayerData())
	//	{
	//		CreateFirendElement(m_PlayerData);
	//	}
	//}
}

void UUI_FriendList::ClearPlayerList()
{
	PlayerList->ClearChildren();
}

//void UUI_FriendList::CreateFirendElement(NClientDataFromServer::FPlayerData PlayerData)
//{
//	if (FirendElementClass && PlayerList)
//	{
//		UUI_FirendElement *FirendElement = CreateWidget<UUI_FirendElement>(GetWorld(), FirendElementClass);
//		if (FirendElement)
//		{
//			FirendElement->InitFirendElement(PlayerData);
//			PlayerList->AddChild(FirendElement);
//			FirendElement->SetParents(this);
//		}
//	}
//}
