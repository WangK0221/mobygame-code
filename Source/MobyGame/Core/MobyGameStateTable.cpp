// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobyGameStateTable.h"
#include "Net/UnrealNetwork.h"
#include "ThreadManage.h"
#include "../Common/MethodUnit.h"
#include "../Character/CharacterInstance/MobyGameCharacter.h"
#include "../Character/CharacterInstance/MobyGameTurretsCharacter.h"

AMobyGameStateTable::AMobyGameStateTable()
{
	static ConstructorHelpers::FObjectFinder<UDataTable> Character_Table(TEXT("/Game/Table/CharacterTable"));
	CharacterTablePtr = Character_Table.Object;

	static ConstructorHelpers::FObjectFinder<UDataTable> Character_Attribute(TEXT("/Game/Table/CharacterAttribute"));
	CharacterAttributePtr = Character_Attribute.Object;
}

const FSkill* AMobyGameStateTable::GetSkillBySkillID(const int32 InSkillID)
{
	for (auto& Tmp : *GetCharacterTablesTemplate())
	{
		if (Tmp->QSkill.ID == InSkillID)
		{
			return &Tmp->QSkill;
		}
		else if (Tmp->WSkill.ID == InSkillID)
		{
			return &Tmp->WSkill;
		}
		else if (Tmp->ESkill.ID == InSkillID)
		{
			return &Tmp->ESkill;
		}
		else if (Tmp->RSkill.ID == InSkillID)
		{
			return &Tmp->RSkill;
		}
	}

	return NULL;
}

const TArray<FCharacterTable*>* AMobyGameStateTable::GetCharacterTablesTemplate()
{
	if (!CacheCharacterTables.Num())
	{
		if (CharacterTablePtr)
		{
			CharacterTablePtr->GetAllRows(TEXT("Character Table"), CacheCharacterTables);
		}
		else
		{
			//???
		}
	}

	return &CacheCharacterTables;
}

const TArray<FCharacterAttribute*> *AMobyGameStateTable::GetCharacterAttributesTemplate()
{
	if (!CacheCharacterAttribute.Num())
	{
		if (CharacterAttributePtr)
		{
			CharacterAttributePtr->GetAllRows(TEXT("Character Table"), CacheCharacterAttribute);
		}
		else
		{
			//???
		}
	}

	return &CacheCharacterAttribute;
}

const FCharacterTable* AMobyGameStateTable::GetCharacterTableTemplate(const int32& InID)
{
	for (auto &Tmp : *GetCharacterTablesTemplate())
	{
		if (Tmp->ID == InID)
		{
			return Tmp;
		}
	}

	return NULL;
}

const FCharacterAttribute* AMobyGameStateTable::GetCharacterAttributeTemplate(const int32& InID)
{
	for (auto& Tmp : *GetCharacterAttributesTemplate())
	{
		if (Tmp->ID == InID)
		{
			return Tmp;
		}
	}

	return NULL;
}

void AMobyGameStateTable::GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

}

void AMobyGameStateTable::BeginPlay()
{
	Super::BeginPlay();
}

int32 AMobyGameStateTable::GetCharacterSkillAttributeID(const UAnimMontage* InAnimMontage)
{
	for (auto& Tmp : *GetCharacterTablesTemplate())
	{
		if (Tmp->QSkill.SkillMontage == InAnimMontage)
		{
			return Tmp->QSkill.ID;
		}
		else if (Tmp->WSkill.SkillMontage == InAnimMontage)
		{
			return Tmp->WSkill.ID;
		}
		else if (Tmp->ESkill.SkillMontage == InAnimMontage)
		{
			return Tmp->ESkill.ID;
		}
		else if (Tmp->RSkill.SkillMontage == InAnimMontage)
		{
			return Tmp->RSkill.ID;
		}
	}

	return INDEX_NONE;
}

const FCharacterTable* AMobyGameStateTable::GetCharacterTableBySkillID(const int32 InSkillID)
{
	for (auto& Tmp : *GetCharacterTablesTemplate())
	{
		if (Tmp->QSkill.ID == InSkillID)
		{
			return Tmp;
		}
		else if (Tmp->WSkill.ID == InSkillID)
		{
			return Tmp;
		}
		else if (Tmp->ESkill.ID == InSkillID)
		{
			return Tmp;
		}
		else if (Tmp->RSkill.ID == InSkillID)
		{
			return Tmp;
		}
	}

	return NULL;
}
