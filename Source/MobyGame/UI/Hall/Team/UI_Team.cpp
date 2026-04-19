// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_Team.h"
#include "../Mis/UI_WidgetArray.h"
//#include "StoneDefenceLib.h"
#include "../Page/UI_Homepage.h"
#include "../Page/UI_HotNews.h"
#include "../Page/UI_FirendNews.h"
#include "../Page/UI_Record.h"
#include "../Page/UI_PlayerAttributes.h"
#include "../Page/UI_SelfNews.h"
#include "../Page/UI_LeaveComments.h"
#include "Components/CheckBox.h"


void UUI_SocialInteraction::NativeConstruct()
{
	Super::NativeConstruct();

	if (Homepage)
	{
		Homepage->OnCheckStateChanged.AddDynamic(this, &UUI_SocialInteraction::CreateHomepageUI);
		CheckArray.Add(Homepage);
	}
	
	if (HotNews)
	{
		HotNews->OnCheckStateChanged.AddDynamic(this, &UUI_SocialInteraction::CreateHotNewsUI);
		CheckArray.Add(HotNews);
	}
		
	if (FriendNews)
	{
		FriendNews->OnCheckStateChanged.AddDynamic(this, &UUI_SocialInteraction::CreateFriendNewsUI);
		CheckArray.Add(FriendNews);
	}
		
	if (Record)
	{
		Record->OnCheckStateChanged.AddDynamic(this, &UUI_SocialInteraction::CreateRecordUI);
		CheckArray.Add(Record);
	}
	
	if (Attributes)
	{
		Attributes->OnCheckStateChanged.AddDynamic(this, &UUI_SocialInteraction::CreateAttributesUI);
		CheckArray.Add(Attributes);
	}
		
	if (SelfNews)
	{
		SelfNews->OnCheckStateChanged.AddDynamic(this, &UUI_SocialInteraction::CreateNewsUI);
		CheckArray.Add(SelfNews);
	}

	if (leaveComments)
	{
		leaveComments->OnCheckStateChanged.AddDynamic(this, &UUI_SocialInteraction::CreateleaveCommentsUI);
		CheckArray.Add(leaveComments);
	}
	
	ShowOneCheckBox(Homepage);
	CreateHomepageUI(false);
}

void UUI_SocialInteraction::ShowOneCheckBox(UCheckBox *CheckBoxType)
{
	for (UCheckBox *NewClick: CheckArray)
	{
		if (NewClick == CheckBoxType)
		{
			NewClick->SetCheckedState(ECheckBoxState::Checked);
		}
		else
		{
			NewClick->SetCheckedState(ECheckBoxState::Unchecked);
		}
	}
}

void UUI_SocialInteraction::CreateHomepageUI(bool ClickedWidget)
{
	//R::CreateAssistWidget<UUI_Homepage, UUI_Array>(this, HomepageClass, UIWidgetArray);
	//ShowOneCheckBox(Homepage);
}

void UUI_SocialInteraction::CreateHotNewsUI(bool ClickedWidget)
{
	//R::CreateAssistWidget<UUI_HotNews, UUI_Array>(this, HostNewsClass, UIWidgetArray);
	ShowOneCheckBox(HotNews);
}

void UUI_SocialInteraction::CreateFriendNewsUI(bool ClickedWidget)
{
	//R::CreateAssistWidget<UUI_FirendNews, UUI_Array>(this, FirendNewsClass, UIWidgetArray);
	ShowOneCheckBox(FriendNews);
}

void UUI_SocialInteraction::CreateNewsUI(bool ClickedWidget)
{
	//R::CreateAssistWidget<UUI_SelfNews, UUI_Array>(this, SelfNewsClass, UIWidgetArray);
	ShowOneCheckBox(SelfNews);
}

void UUI_SocialInteraction::CreateRecordUI(bool ClickedWidget)
{
	//R::CreateAssistWidget<UUI_Record, UUI_Array>(this, RecordClass, UIWidgetArray);
	ShowOneCheckBox(Record);
}

void UUI_SocialInteraction::CreateAttributesUI(bool ClickedWidget)
{
	//R::CreateAssistWidget<UUI_PlayerAttributes, UUI_Array>(this, PlayerAttributesClass, UIWidgetArray);
	ShowOneCheckBox(Attributes);
}

void UUI_SocialInteraction::CreateleaveCommentsUI(bool ClickedWidget)
{
	//R::CreateAssistWidget<UUI_LeaveComments, UUI_Array>(this, LeaveCommentsClass, UIWidgetArray);
	ShowOneCheckBox(leaveComments);
}

void UUI_SocialInteraction::OpenWidgetArray()
{

}

void UUI_SocialInteraction::CloseWidgetArray()
{

}
