// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_Shopping.h"
#include "Components/UniformGridPanel.h"
#include "Components/ScrollBox.h"
#include "Components/CheckBox.h"
#include "../Shopping/Element/UI_ShoppingElement.h"
#include "Components/UniformGridSlot.h"
//#include "LoginGameInstance.h"
#include "Components/ScrollBoxSlot.h"
//#include "M_StaticLoadingManage.h"
#include "../../Common/Character/CharacterSkin/UI_CharacterSkinElement.h"
//#include "M_LocalDataManage.h"
#include "../../Common/Character/CharacterSkin/UI_CharacterSkinList.h"
//#include "StoneDefenceLib.h"

UUI_Shopping::UUI_Shopping(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	CurrentCharacterInfoID = 0;
}

void UUI_Shopping::InitCharacterList()
{
	CharacterList->ClearChildren();

	InitArrange(4);
}

void UUI_Shopping::InitTool()
{
	CharacterList->ClearChildren();
}

void UUI_Shopping::InitSkin()
{
	if (SkinList && CurrentCharacterInfoID != 0)
	{
		////???
		//SkinList->Clear();
		////Ƥ???
		//TArray<FCharacterSkinInfoData *> CharacterSkinInfoArray;

		//if (GetCurrentGameState<AStoneDefenceGameIIState>())
		//{
		//	CharacterSkinInfoArray = MLocalDataManage::Get()->FindTable<FCharacterSkinInfoData>(ETableDataType::CHARACTER_SKIN);
		//}
		//
		//TArray<UWidget *> WidgetElement;
		//for (int32 j = 0; j < CharacterSkinInfoArray.Num(); j++)
		//{
		//	UUI_CharacterSkinElement *ShopSlot = CreateWidget<UUI_CharacterSkinElement>(GetWorld(), CharacterSkinElementClass);

		//	if (ShopSlot)
		//	{
		//		ShopSlot->SetImageByTexture2D(MStaticLoadingManage::Get()->Load<UTexture2D>(CharacterSkinInfoArray[j]->ICOPath));

		//		ShopSlot->SetCharacterID(CurrentCharacterInfoID);
		//		ShopSlot->SetSkinID(CharacterSkinInfoArray[j]->ID);

		//		ShopSlot->SetPriceAndMoney(
		//			(int32)CharacterSkinInfoArray[j]->ComsumeGlod,
		//			(int32)CharacterSkinInfoArray[j]->Money);

		//		ShopSlot->SetParents(this);
		//		ShopSlot->SetCharacterSkinList(SkinList);

		//		WidgetElement.Add(ShopSlot);
		//	}
		//}

		//SkinList->Append(WidgetElement);
	}
}

void UUI_Shopping::NativeConstruct()
{
	Super::NativeConstruct();

	InitCharacterList();

	InitSkin();
}

void UUI_Shopping::NativeDestruct()
{
	Super::NativeDestruct();
}

void UUI_Shopping::InitArrange(int32 ElementRow)
{
	if (ElementRow != 0)
	{
		//TArray<FCharacterInfoData*> CharacterInfoData = MLocalDataManage::Get()->FindTable<FCharacterInfoData>(ETableDataType::CHARACTER_INFO);
		//int32 CharacterInfoDataNum = CharacterInfoData.Num();
		//int32 RowNum = 0;

		//if (CharacterInfoDataNum > ElementRow)
		//{
		//	RowNum = CharacterInfoDataNum / ElementRow;
		//}
		//else
		//{
		//	RowNum = 1;
		//}

		//if (ShoppingElementClass && CharacterList)
		//{
		//	for (int32 i = 0; i < RowNum; i++)
		//	{
		//		for (int32 j = 0; j < R::CheckNumbers(CharacterInfoDataNum - RowNum * i, ElementRow); j++)
		//		{
		//			UUI_ShoppingElement *ShopSlot = CreateWidget<UUI_ShoppingElement>(GetWorld(), ShoppingElementClass);

		//			if (ShopSlot)
		//			{
		//				UUniformGridSlot *UniformGridSlot = Cast<UUniformGridSlot>(CharacterList->AddChild(ShopSlot));

		//				if (UniformGridSlot)
		//				{
		//					//UniformGridSlot->SetHorizontalAlignment(HAlign_Fill);

		//					UniformGridSlot->SetRow(i);
		//					UniformGridSlot->SetColumn(j);
		//				}

		//				ShopSlot->SetParents(this);

		//				int32 NewNum = i*j + j;

		//				ShopSlot->SetCharacterID(CharacterInfoData[NewNum]->ID);
		//				ShopSlot->SetImageByTexture2D(MStaticLoadingManage::Get()->Load<UTexture2D>(CharacterInfoData[NewNum]->ICOPath));
		//				ShopSlot->SetPriceAndMoney(
		//					(int32)CharacterInfoData[NewNum]->ComsumeGlod,
		//					(int32)CharacterInfoData[NewNum]->Money);
		//			}
		//		}
		//	}
		//}
	}
}
