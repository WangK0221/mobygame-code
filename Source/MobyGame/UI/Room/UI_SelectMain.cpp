// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_SelectMain.h"
//#include "M_LocalDataManage.h"
//#include "M_StaticLoadingManage.h"
#include "../Common/Character/CharacterSkin/UI_CharacterSkinElement.h"
#include "Element/Character/UI_CharacterSkill.h"
#include "../Common/Character/CharacterSkin/UI_CharacterSkinList.h"
#include "Element/Character/UI_CharacterPool.h"
#include "MobyGame/MobyGameInstance.h"
#include "ThreadManage.h"
#include "UObject/SimpleController.h"
#include "MobyNetDataStruct.h"
#include "Protocols/HallProtocols.h"

UUI_SelectMain::UUI_SelectMain(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	CurrentCharacterInfoID = 0;
}

void UUI_SelectMain::NativeConstruct()
{
	Super::NativeConstruct();

	//SkillIintroduction->SetParents(this);
	CharacterSkillByKeyQ->SetParents(this);
	CharacterSkillByKeyW->SetParents(this);
	CharacterSkillByKeyE->SetParents(this);
	CharacterSkillByKeyR->SetParents(this);
	CharacterSkillPassive->SetParents(this);
	CharacterPool->SetParents(this);
	CharacterPool->InitCharacterPoolList(2);

#if WITH_EDITOR
	//??????ȷ??????Ѿ?ע?ᵽ ???????
	GThread::Get()->GetCoroutines().BindLambda(1.f, [&]()
	{
		if (MobyGameInstancePtr.IsValid())
		{
			//??ͻ????????
			MobyGameInstancePtr->SimulateLinkServer();
		}
	});
#else
	BindClientRcv();
#endif
}

void UUI_SelectMain::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

#if WITH_EDITOR
	if (MobyGameInstancePtr.IsValid())
	{
		//??ͻ????????ģ????
		MobyGameInstancePtr->TickSimulateLink(InDeltaTime);
	}
#endif
}

void UUI_SelectMain::OpenSkillIintroduction()
{
	if (SelectMainInfoStyle.bSkillIintroduction == false)
	{
		//PlayAnimation(GetNameWidgetAnimation(TEXT("SkillIintroductionAnimationIn")));
		SelectMainInfoStyle.bSkillIintroduction = true;
	//	SkillIintroduction->SetVisibility(ESlateVisibility::Visible);
	}
}

void UUI_SelectMain::InitSkin()
{
	if (SkinList && CurrentCharacterInfoID != 0)
	{
		//???
		SkinList->Clear();
		//Ƥ???
		//TArray<FCharacterSkinInfoData *> CharacterSkinInfoArray;

		//if (GetCurrentGameState<AStoneDefenceGameIIState>())
		//{
		//	CharacterSkinInfoArray = MLocalDataManage::Get()->FindTable<FCharacterSkinInfoData>(ETableDataType::CHARACTER_SKIN);
		//}

	/*	TArray<UWidget *> WidgetElement;
		for (int32 j = 0; j < CharacterSkinInfoArray.Num(); j++)
		{
			UUI_CharacterSkinElement *ShopSlot = CreateWidget<UUI_CharacterSkinElement>(GetWorld(), CharacterSkinElementClass);

			if (ShopSlot)
			{
				ShopSlot->SetImageByTexture2D(MStaticLoadingManage::Get()->Load<UTexture2D>(CharacterSkinInfoArray[j]->ICOPath));

				ShopSlot->SetCharacterID(CurrentCharacterInfoID);
				ShopSlot->SetSkinID(CharacterSkinInfoArray[j]->ID);

				ShopSlot->SetPriceAndMoney(
					(int32)CharacterSkinInfoArray[j]->ComsumeGlod,
					(int32)CharacterSkinInfoArray[j]->Money);

				ShopSlot->SetParents(this);
				ShopSlot->SetCharacterSkinList(SkinList);

				WidgetElement.Add(ShopSlot);
			}
		}

		SkinList->Append(WidgetElement);*/
	}
}

void UUI_SelectMain::CloseSkillIintroduction()
{
	if (SelectMainInfoStyle.bSkillIintroduction == true)
	{
		//PlayAnimation(GetNameWidgetAnimation(TEXT("SkillIintroductionAnimationOut")));
		SelectMainInfoStyle.bSkillIintroduction = false;
	//	SkillIintroduction->SetVisibility(ESlateVisibility::Hidden);
	}
}

void UUI_SelectMain::RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel)
{
	Super::RecvProtocol(ProtocolNumber, Channel);
}

void UUI_SelectMain::CancelMatchResponses(EMatchCancellationType MatchCancellationType)
{
	Super::CancelMatchResponses(MatchCancellationType);
}
