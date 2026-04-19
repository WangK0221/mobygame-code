// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MethodUnit.h"

#define LOCTEXT_NAMESPACE "MethodUnit"

namespace MethodUnit
{
	const FSlotAttribute* GetSlotAttributeByPlayer(AMobyGamePlayerState* InPlayerState, const UAnimMontage* InMontage)
	{
		if (InPlayerState)
		{
			//I.??SkillID
			int32 SikllID = INDEX_NONE;
			if (AMobyGameState * InState = GetGameState(InPlayerState->GetWorld()))
			{
				SikllID = InState->GetCharacterSkillAttributeID(InMontage);
			}
			
			//II.ͨ??DѰ???
			if (SikllID != INDEX_NONE)
			{
				return InPlayerState->GetSlotAttributeBySkillID(SikllID);
			}
		}	

		return NULL;
	}

	AMobyPawn* GetPawn(UWorld* NewWorld, const int64& InPlayerID)
	{
		AMobyPawn* InNewPawn = NULL;
		ServerCallAllPlayer<AMobyPawn>(NewWorld, [&](AMobyPawn* InPawn)->EServerCallType
		{
			if (InPawn->GetPlayerID() == InPlayerID)
			{
				InNewPawn = InPawn;
				return EServerCallType::PROGRESS_COMPLETE;
			}
			return EServerCallType::INPROGRESS;
		});

		return InNewPawn;
	}

	AMobyPawn* GetPawn(UWorld* NewWorld)
	{
		if (NewWorld && NewWorld->GetFirstPlayerController())
		{
			return NewWorld->GetFirstPlayerController()->GetPawn<AMobyPawn>();
		}

		return NULL;
	}

	FCharacterAttribute* GetCharacterAttributeByPlayerID(UWorld* NewWorld, int64 InPlayerID)
	{
		if (AMobyGameState* InGameStatre = GetGameState(NewWorld))
		{
			return InGameStatre->GetCharacterAttribute(InPlayerID);
		}

		return NULL;
	}

	FString GetCurrentCount(float NewTimeCount)
	{
		const int32 NewOurTime = FMath::Max(0, FMath::TruncToInt(NewTimeCount));
		const int32 NewMinrutes = NewOurTime / 60;
		const int32 NewSeconds = NewOurTime % 60;

		return FString::Printf(TEXT("%02d:%02d"), NewMinrutes, NewSeconds);
	}

	AMobyGameState* GetGameState(UWorld* NewWorld)
	{
		if (NewWorld)
		{
			return NewWorld->GetGameState<AMobyGameState>();
		}

		return NULL;
	}

	const FCharacterTable* GetCharacterTableByCharacterID(UWorld* NewWorld, int32 InCharacterID)
	{
		if (AMobyGameState* InGameStatre = GetGameState(NewWorld))
		{
			return InGameStatre->GetCharacterTableTemplate(InCharacterID);
		}

		return NULL;
	}

	const FCharacterTable* GetCharacterTableByPlayerID(UWorld* NewWorld, int64 InPlayerID)
	{
		int32 InCharacterID = GetCharacterID(NewWorld, InPlayerID);
		if (InCharacterID != INDEX_NONE)
		{
			return GetCharacterTableByCharacterID(NewWorld, InCharacterID);
		}

		return NULL;
	}

	int32 GetCharacterID(UWorld* NewWorld, int64 InPlayerID)
	{
		if (AMobyGameState* InState = GetGameState(NewWorld))
		{
			return InState->GetCharacterID(InPlayerID);
		}

		return INDEX_NONE;
	}

	bool IsPlayer(UWorld* NewWorld, int64 InPlayerID)
	{
		bool bPlayer = false;
		ServerCallAllPlayerState<AMobyGamePlayerState>(NewWorld, [&](AMobyGamePlayerState* InPlayerState)->EServerCallType
		{
			if (InPlayerState->GetPlayerId() == InPlayerID)
			{
				bPlayer = true;
				return EServerCallType::PROGRESS_COMPLETE;
			}

			return EServerCallType::INPROGRESS;
		});

		return bPlayer;
	}

	AMobyGameCharacter* GetGameCharacterForce(UWorld* NewWorld, const int64& InPlayerID)
	{
		for (TActorIterator<AMobyGameCharacter> It(NewWorld, AMobyGameCharacter::StaticClass()); It; ++It)
		{
			if (AMobyGameCharacter* InCharacter = Cast<AMobyGameCharacter>(*It))
			{
				if (InCharacter->GetPlayerID() == InPlayerID)
				{
					return InCharacter;
				}
			}
		}

		return NULL;
	}

	void ServerCallAllPlayerData(UWorld* NewWorld, TFunction<EServerCallType(const UPlayerDataComponent*)> InImplement)
	{
		ServerCallAllPlayerState<AMobyGamePlayerState>(NewWorld, [&](AMobyGamePlayerState* InPlayerState)->EServerCallType
		{
			if (InPlayerState->GetPlayerData())
			{
				return InImplement(InPlayerState->GetPlayerData());
			}

			return EServerCallType::PROGRESS_COMPLETE;
		});
	}


	AMobyGamePlayerState* GetPlayerState(UWorld* NewWorld, const int64& InPlayerID)
	{
		AMobyGamePlayerState* InNewPlayerState = NULL;
		ServerCallAllPlayerState<AMobyGamePlayerState>(NewWorld,
		[&](AMobyGamePlayerState* InPlayerState) ->EServerCallType
		{
			if (InPlayerState->GetPlayerId() == InPlayerID)
			{
				InNewPlayerState = InPlayerState;
				return EServerCallType::PROGRESS_COMPLETE;
			}

			return EServerCallType::INPROGRESS;
		});

		return InNewPlayerState;
	}

	AMobyGamePlayerState* GetPlayerState(UWorld* NewWorld)
	{
		if (NewWorld && NewWorld->GetFirstPlayerController())
		{
			return NewWorld->GetFirstPlayerController()->GetPlayerState<AMobyGamePlayerState>();
		}

		return NULL;
	}

	template<class T>
	void ServerCallAllPlayerState(UWorld* NewWorld, TFunction<EServerCallType(T*)> InImplement)
	{
		ServerCallAllPlayerController<APlayerController>(NewWorld, [&](APlayerController* InPlayerContoroller)->EServerCallType
			{
				if (T* InState = InPlayerContoroller->GetPlayerState<T>())
				{
					return InImplement(InState);
				}

				return EServerCallType::PROGRESS_COMPLETE;
			});
	}

	template<class T>
	void ServerCallAllPlayerController(UWorld* NewWorld, TFunction<EServerCallType(T*)> InImplement)
	{
		for (FConstPlayerControllerIterator It = NewWorld->GetPlayerControllerIterator(); It; ++It)
		{
			if (T* InPlayerController = Cast<T>(It->Get()))
			{
				if (InImplement(InPlayerController) == EServerCallType::PROGRESS_COMPLETE)
				{
					break;
				}
			}
		}
	}

	template<class T>
	void ServerCallAllPlayer(UWorld* NewWorld, TFunction<EServerCallType(T*)> InImplement)
	{
		ServerCallAllPlayerController<APlayerController>(NewWorld, [&](APlayerController* InPlayerContoroller)->EServerCallType
			{
				if (T* InPawn = Cast<T>(InPlayerContoroller->GetPawn()))
				{
					return InImplement(InPawn);
				}

				return EServerCallType::PROGRESS_COMPLETE;
			});
	}

	template<class T>
	void ServerCallAllCharacterAI(UWorld* NewWorld, TFunction<EServerCallType(T*)> InImplement)
	{
		ServerCallAllPlayer<AMobyPawn>(NewWorld, [&](AMobyPawn* InPawn)->EServerCallType
		{
			return InImplement(InPawn->GetControllerCharacter());
		});
	}

	template<class T>
	void ServerCallAllCharacter(UWorld* NewWorld, TFunction<EServerCallType(T*)> InImplement)
	{
		for (TActorIterator<T> It(NewWorld, T::StaticClass()); It; ++It)
		{
			if (T* InCharacter = Cast<T>(*It))
			{
				if (InImplement(InCharacter) == EServerCallType::PROGRESS_COMPLETE)
				{
					break;
				}
			}
		}
	}

	bool SlotAttributeValueToDescription(const FSlotAttributeValue* InValue, FText& OutString, const FText& ColorTag, const FText& DescriptiveTag)
	{
		if (InValue->Value != 0.f)
		{
			if (InValue->GainType == ESlotAttributeGainType::SLOTATTRIBUTETYPE_ADD)
			{
				if (InValue->ValueType == ESlotAttributeValueType::SLOTATTRIBUTEVALUE_VALUE)
				{
					OutString = FText::Format(LOCTEXT("SlotAttribute_add_value", " increased <{0}> +{1}</> {2} "), ColorTag, FText::AsNumber((int32)InValue->Value), DescriptiveTag);
				}
				else if (InValue->ValueType == ESlotAttributeValueType::SLOTATTRIBUTEVALUE_PERCENTAGE)
				{
					OutString = FText::Format(LOCTEXT("SlotAttribute_add_percentage", " add <{0}> +{1}%</> overall {2} "), ColorTag, FText::AsNumber((int32)(InValue->Value * 100.f)), DescriptiveTag);
				}
			}
			else  if (InValue->GainType == ESlotAttributeGainType::SLOTATTRIBUTETYPE_SUBTRACT)//???Ϊ?
			{
				if (InValue->ValueType == ESlotAttributeValueType::SLOTATTRIBUTEVALUE_VALUE)
				{
					OutString = FText::Format(LOCTEXT("SlotAttribute_subtract_value", " cause <Red> -{0}</> {1} to the opponent "), FText::AsNumber((int32)InValue->Value), DescriptiveTag);
				}
				else if (InValue->ValueType == ESlotAttributeValueType::SLOTATTRIBUTEVALUE_PERCENTAGE)
				{
					OutString = FText::Format(LOCTEXT("SlotAttribute_subtract_percentage", " cause <Red> -{0}%</> {1} to the other party "), FText::AsNumber((int32)(InValue->Value * 100)), DescriptiveTag);
				}
			}
		}

		return !OutString.IsEmpty();
	}

	bool GetAttributeDescription(UWorld* NewWorld, int32 InID, FText& OutString)
	{
		if (InID != INDEX_NONE)
		{
			if (AMobyGamePlayerState* InPlayerState = GetPlayerState(NewWorld))
			{
				if (const FSlotAttribute* InAttribute = InPlayerState->GetSlotAttributeTemplate(InID))
				{
					return GetBaseAttributeDescription(InAttribute, OutString);
				}
			}
		}

		return false;
	}

	bool GetBaseAttributeDescription(const FSlotAttribute* InAttribute, FText& OutString)
	{
		if (InAttribute)
		{
			//Health
			{
				FText Attribute;
				if (SlotAttributeValueToDescription(&InAttribute->Health, Attribute, FText::FromString(TEXT("Green")), LOCTEXT("Attr_HP", "Health")))
				{
					OutString = FText::Format(LOCTEXT("AttributeValue_Health", "{0} {1}"), OutString, Attribute);
				}
			}

			//Mana
			{
				FText Attribute;
				if (SlotAttributeValueToDescription(&InAttribute->Mana, Attribute, FText::FromString(TEXT("Blue")), LOCTEXT("Attr_MP", "Mana")))
				{
					OutString = FText::Format(LOCTEXT("BaseAttribute_Mana", "{0}{1}"), OutString, Attribute);
				}
			}
			//PhysicalAttack
			{
				FText Attribute;
				if (SlotAttributeValueToDescription(&InAttribute->PhysicalAttack, Attribute, FText::FromString(TEXT("Brown")), LOCTEXT("Attr_PhysicalAttack", "PhysicalAttack")))
				{
					OutString = FText::Format(LOCTEXT("BaseAttribute_PhysicalAttack", "{0}{1}"), OutString, Attribute);
				}
			}
			//CriticalStrike
			{
				FText Attribute;
				if (SlotAttributeValueToDescription(&InAttribute->CriticalStrike, Attribute, FText::FromString(TEXT("Gules")), LOCTEXT("Attr_CriticalStrike", "CriticalStrike")))
				{
					OutString = FText::Format(LOCTEXT("BaseAttribute_CriticalStrike", "{0}{1}"), OutString, Attribute);
				}
			}
			//Anger
			{
				FText Attribute;
				if (SlotAttributeValueToDescription(&InAttribute->Anger, Attribute, FText::FromString(TEXT("Yellow")), LOCTEXT("Attr_Anger", "Anger")))
				{
					OutString = FText::Format(LOCTEXT("BaseAttribute_Anger", "{0}{1}"), OutString, Attribute);
				}
			}
			//Armor
			{
				FText Attribute;
				if (SlotAttributeValueToDescription(&InAttribute->Armor, Attribute, FText::FromString(TEXT("DarkBrown")), LOCTEXT("Attr_Armor", "Armor")))
				{
					OutString = FText::Format(LOCTEXT("BaseAttribute_Armor", "{0}{1}"), OutString, Attribute);
				}
			}
			//MagicAttack
			{
				FText Attribute;
				if (SlotAttributeValueToDescription(&InAttribute->MagicAttack, Attribute, FText::FromString(TEXT("LightBlue")), LOCTEXT("Attr_MagicAttack", "MagicAttack")))
				{
					OutString = FText::Format(LOCTEXT("BaseAttribute_MagicAttack", "{0}{1}"), OutString, Attribute);
				}
			}
			//MagicDefense
			{
				FText Attribute;
				if (SlotAttributeValueToDescription(&InAttribute->MagicDefense, Attribute, FText::FromString(TEXT("Navyblue")), LOCTEXT("Attr_MagicDefense", "MagicDefense")))
				{
					OutString = FText::Format(LOCTEXT("BaseAttribute_MagicDefense", "{0}{1}"), OutString, Attribute);
				}
			}
			//PhysicalPenetration
			{
				FText Attribute;
				if (SlotAttributeValueToDescription(&InAttribute->PhysicalPenetration, Attribute, FText::FromString(TEXT("LightBrown")), LOCTEXT("Attr_PhysicalPenetration", "PhysicalPenetration")))
				{
					OutString = FText::Format(LOCTEXT("BaseAttribute_PhysicalPenetration", "{0}{1}"), OutString, Attribute);
				}
			}
			//MagicPenetration
			{
				FText Attribute;
				if (SlotAttributeValueToDescription(&InAttribute->MagicPenetration, Attribute, FText::FromString(TEXT("PurpleBlue")), LOCTEXT("Attr_MagicPenetration", "MagicPenetration")))
				{
					OutString = FText::Format(LOCTEXT("BaseAttribute_MagicPenetration", "{0}{1}"), OutString, Attribute);
				}
			}
			//WalkSpeed
			{
				FText Attribute;
				if (SlotAttributeValueToDescription(&InAttribute->WalkSpeed, Attribute, FText::FromString(TEXT("LightGreen")), LOCTEXT("Attr_WalkSpeed", "WalkSpeed")))
				{
					OutString = FText::Format(LOCTEXT("BaseAttribute_WalkSpeed", "{0}{1}"), OutString, Attribute);
				}
			}
			//AttackSpeed
			{
				FText Attribute;
				if (SlotAttributeValueToDescription(&InAttribute->AttackSpeed, Attribute, FText::FromString(TEXT("BrownYellow")), LOCTEXT("Attr_AttackSpeed", "AttackSpeed")))
				{
					OutString = FText::Format(LOCTEXT("BaseAttribute_AttackSpeed", "{0}{1}"), OutString, Attribute);
				}
			}

			return true;
		}

		return false;
	}

	void TipRegistration(UUI_Tip* Tip, const FSlotAttribute* InSlotAttribute)
	{
		//?Ѱ ??
		{
			FText BaseString;
			GetBaseAttributeDescription(InSlotAttribute, BaseString);
			Tip->SetTextAction(BaseString);
		}

		//?Ѱ ????
		{
			FText BaseString;
			GetBaseAttributeDescription(InSlotAttribute->Buff, BaseString);
			Tip->SetTextPassive(BaseString);
		}

		//?Ѱ ???
		{
			FText BaseString;
			GetBaseAttributeDescription(InSlotAttribute->Skill, BaseString);
			Tip->SetTextActive(BaseString);
		}
	}

	void RegisterSlotAttribute(AMobyGamePlayerState* InPlayerState, FSlotAttribute& InSlotAttribute)
	{
		//?ȼ???????
		if (InSlotAttribute.AddLevelID != INDEX_NONE)
		{
			if (const FSlotAttribute* InLvSlotAttribute = InPlayerState->GetSlotAttributeTemplate(InSlotAttribute.AddLevelID))
			{
				InSlotAttribute.AddLevelValue = InLvSlotAttribute;
			}
		}

		if (InSlotAttribute.BuffID != INDEX_NONE)
		{
			if (const FSlotAttribute* InBufSlotAttribute = InPlayerState->GetSlotAttributeTemplate(InSlotAttribute.BuffID))
			{
				InSlotAttribute.Buff = InBufSlotAttribute;
			}
		}

		if (InSlotAttribute.SkillID != INDEX_NONE)
		{
			if (const FSlotAttribute* InSkillSlotAttribute = InPlayerState->GetSlotAttributeTemplate(InSlotAttribute.SkillID))
			{
				InSlotAttribute.Skill = InSkillSlotAttribute;
			}
		}
	}
}

#undef LOCTEXT_NAMESPACE

