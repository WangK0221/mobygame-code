// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_CharacterPool.h"
#include "Components/UniformGridPanel.h"
#include "../../../Common/Character/Element/UI_CharacterElement.h"
#include "Components/UniformGridSlot.h"
#include "../../../../MobyGameState.h"
#include "../../../../Table/CharacterTable.h"
#include "../../../../MobyGameType.h"

void UUI_CharacterPool::NativeConstruct()
{
	Super::NativeConstruct();

	InitCharacterPoolList(2);
}

void UUI_CharacterPool::InitCharacterPoolList(int32 InNumColumn)
{
	if (InNumColumn != 0)
	{
		CharList->ClearChildren();

		if (AMobyGameStateTable* InGameState = GetWorld()->GetGameState<AMobyGameStateTable>())
		{
			if (const TArray<FCharacterTable*>* InCharacterTables = InGameState->GetCharacterTablesTemplate())
			{
				TArray<FCharacterTable*> CharacterInfoData;
				for (auto& Tmp : *InCharacterTables)
				{
					if (Tmp->CharacterType == ECharacterType::PLAYER)
					{
						CharacterInfoData.Add(Tmp);
					}
				}

				int32 RowNum = CharacterInfoData.Num() + 1;
				for (int32 i = 0; i < RowNum; i++)
				{
					for (size_t j = 0; j < InNumColumn; j++)
					{
						int32 Index = j + InNumColumn * i;
						if (CharacterInfoData.IsValidIndex(Index))
						{
							if (FCharacterTable* InCharacter = CharacterInfoData[Index])
							{
								if (UUI_CharacterElement* CharacterSlot = CreateWidget<UUI_CharacterElement>(GetWorld(), UI_CharacterElementClass))
								{
									if (UUniformGridSlot* UniformGridSlot = Cast<UUniformGridSlot>(CharList->AddChild(CharacterSlot)))
									{
										if (UniformGridSlot)
										{
											UniformGridSlot->SetHorizontalAlignment(HAlign_Fill);

											UniformGridSlot->SetRow(i);
											UniformGridSlot->SetColumn(j);
										}
									}

									//ע???
									CharacterSlot->SetParents(GetParents());

									CharacterSlot->SetCharacterID(InCharacter->ID);
									CharacterSlot->SetImageByTexture2D(InCharacter->CharacterIcon);
								}
							}
						}
					}
				}
			}
		}
	}

	//if (ElementRow != 0)
	//{
	//	CharList->ClearChildren();

	//	TArray<FCharacterInfoData*> CharacterInfoData = MLocalDataManage::Get()->FindTable<FCharacterInfoData>(ETableDataType::CHARACTER_INFO);
	//	int32 CharacterInfoDataNum = CharacterInfoData.Num();
	//	int32 RowNum = 0;

	//	if (CharacterInfoDataNum > ElementRow)
	//	{
	//		RowNum = CharacterInfoDataNum / ElementRow;
	//	}
	//	else
	//	{
	//		RowNum = 1;
	//	}

	//	if (UI_CharacterElementClass && CharList)
	//	{
	//		for (int32 i = 0; i < RowNum; i++)
	//		{
	//			for (int32 j = 0; j < R::CheckNumbers(CharacterInfoDataNum - RowNum * i, ElementRow); j++)
	//			{
	//				UUI_CharacterElement *CharacterSlot = CreateWidget<UUI_CharacterElement>(GetWorld(), UI_CharacterElementClass);

	//				if (CharacterSlot)
	//				{
	//					UUniformGridSlot *UniformGridSlot = Cast<UUniformGridSlot>(CharList->AddChild(CharacterSlot));

	//					if (UniformGridSlot)
	//					{
	//						//UniformGridSlot->SetHorizontalAlignment(HAlign_Fill);

	//						UniformGridSlot->SetRow(j);
	//						UniformGridSlot->SetColumn(i);
	//					}

	//					CharacterSlot->SetParents(GetParents());

	//					int32 NewNum = i*j + j;

	//					CharacterSlot->SetCharacterID(CharacterInfoData[NewNum]->ID);
	//					CharacterSlot->SetImageByTexture2D(MStaticLoadingManage::Get()->Load<UTexture2D>(CharacterInfoData[NewNum]->ICOPath));
	//				}
	//			}
	//		}
	//	}
	//}
}
