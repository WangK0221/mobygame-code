// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_ServerSlot.h"
#include "UI_ServerIn.h"
#include "Components/TextBlock.h"
#include "UI_ServerList.h"
#include "Components/Button.h"

//UI_ServerSlot::UI_ServerSlot()
//{
//
//}

void UUI_ServerSlot::NativeConstruct()
{
	Super::NativeConstruct();

	if (ServerSlotButton)
	{
		ServerSlotButton->OnReleased.AddDynamic(this, &UUI_ServerSlot::SelectServer);
	}
}

void UUI_ServerSlot::NativeDestruct()
{
	Super::NativeDestruct();
}

void UUI_ServerSlot::InitServerSlot(FText CurrentServerName)
{
	if (ServerName)
	{
		ServerName->SetText(CurrentServerName);
	}
}

void UUI_ServerSlot::SelectServer()
{
	//?رշ???б?
	GetParents<UUI_ServerList>()->GetParents<UUI_ServerIn>()->CloseServerList();

	GetParents<UUI_ServerList>()->GetParents<UUI_ServerIn>()->SetServerName(ServerName->GetText());
	GetParents<UUI_ServerList>()->GetParents<UUI_ServerIn>()->SetCurrentAddr(Addr);
}

void UUI_ServerSlot::SetServerAddr(const FSimpleAddr& InAddr)
{
	Addr = InAddr;
}
