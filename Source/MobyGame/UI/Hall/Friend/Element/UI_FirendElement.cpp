// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_FirendElement.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "../UI_FriendList.h"
#include "../../UI_HallMain.h"

void UUI_FirendElement::NativeConstruct()
{
	Super::NativeConstruct();

	if (ChatButton)
		ChatButton->OnReleased.AddDynamic(this, &UUI_FirendElement::ClickedChat);

	if (AddAndSubtracFirendButton)
		AddAndSubtracFirendButton->OnReleased.AddDynamic(this, &UUI_FirendElement::AddAndSubtracFirend);
}

void UUI_FirendElement::NativeDestruct()
{
	Super::NativeDestruct();
}

//void UUI_FirendElement::InitFirendElement(NClientDataFromServer::FPlayerData PlayerData)
//{
//	PlayerName->SetText(PlayerData.PlayerName);
//}

void UUI_FirendElement::ClickedChat()
{
	if (GetParents<UUI_FriendList>())
	{
		if (GetParents<UUI_FriendList>()->GetParents<UUI_HallMain>())
		{
			GetParents<UUI_FriendList>()->GetParents<UUI_HallMain>()->CreateChatWindow();
		}
	}
}

void UUI_FirendElement::AddAndSubtracFirend()
{

}
