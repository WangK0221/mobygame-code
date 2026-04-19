// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_ServerList.h"
#include "UI_ServerSlot.h"
#include "Components/EditableTextBox.h"
#include "Components/WrapBoxSlot.h"
#include "Components/Button.h"
#include "Components/WrapBox.h"

void UUI_ServerList::NativeConstruct()
{
	Super::NativeConstruct();

	SearchServer->OnTextChanged.AddDynamic(this, &UUI_ServerList::SearchServerFromList);
	
	ChinaButton->OnReleased.AddDynamic(this, &UUI_ServerList::China);
	EuropeButton->OnReleased.AddDynamic(this, &UUI_ServerList::Europe);
	AfricaButton->OnReleased.AddDynamic(this, &UUI_ServerList::Africa);

	InitServetList();
}

void UUI_ServerList::NativeDestruct()
{
	Super::NativeDestruct();
}

void UUI_ServerList::AddSeverSlot(const FGateInfo& InInfo)
{
	if (UUI_ServerSlot* SerSlot = CreateWidget<UUI_ServerSlot>(GetWorld(), SetverSlotClass))
	{
		if (UWrapBoxSlot* BoxSlot = Cast<UWrapBoxSlot>(HallServerList->AddChild(SerSlot)))
		{
			BoxSlot->SetPadding(FMargin(50.f,10.f,50.f,10.f));
		}

		SerSlot->InitServerSlot(FText::FromString(FString(UTF8_TO_TCHAR(InInfo.Name))));
		SerSlot->SetServerAddr(InInfo.Addr);

		SerSlot->SetParents(this);
	}
}

void UUI_ServerList::Clear()
{
	if (HallServerList)
	{
		HallServerList->ClearChildren();
	}
}

void UUI_ServerList::InitServetList()
{
	Clear();

	//?ʾ????
	China();
}

void UUI_ServerList::China()
{
	ClearPlayerList();

	for (auto &Tmp : ChinaNetInfo)
	{
		AddSeverSlot(Tmp);
	}
}

void UUI_ServerList::Europe()
{
	ClearPlayerList();
}

void UUI_ServerList::Africa()
{
	ClearPlayerList();
}

void UUI_ServerList::ClearPlayerList()
{
	HallServerList->ClearChildren();
}

void UUI_ServerList::SearchServerFromList(const FText& Text)
{
	ClearPlayerList();

	if (Text.ToString() == "")
	{
		InitServetList();
	}
	else
	{
		CreateServerElement(Text);
	}
}

void UUI_ServerList::CreateServerElement(FText NewTex)
{

}

void UUI_ServerList::SetChinaNetInfo(const TArray <FGateInfo>& InNetInfo)
{
	ChinaNetInfo = InNetInfo;

	InitServetList();
}
