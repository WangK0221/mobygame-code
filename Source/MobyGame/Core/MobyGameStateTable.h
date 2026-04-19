// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MobyGameStateBase.h"
#include "../Data/MisData.h"
#include "../Table/CharacterTable.h"
#include "../Table/CharacterAttribute.h"
#include "MobyGameStateTable.generated.h"

struct FSkill;
UCLASS()
class MOBYGAME_API AMobyGameStateTable : public AMobyGameStateBase
{
	GENERATED_BODY()

	friend class AMobyGameGameMode;
public:
	AMobyGameStateTable();
	
	const TArray<FCharacterTable*>* GetCharacterTablesTemplate();
	const TArray<FCharacterAttribute*> *GetCharacterAttributesTemplate();
	const FCharacterTable* GetCharacterTableTemplate(const int32& InID);
	const FCharacterAttribute* GetCharacterAttributeTemplate(const int32& InID);
	int32 GetCharacterSkillAttributeID(const UAnimMontage* InAnimMontage);
	const FCharacterTable* GetCharacterTableBySkillID(const int32 InSkillID);
	const FSkill* GetSkillBySkillID(const int32 InSkillID);
protected:
	virtual void BeginPlay() override;

	//RPC
public:

protected:
	virtual void GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const override;

protected:
	UPROPERTY()
	UDataTable* CharacterTablePtr;

	UPROPERTY()
	UDataTable* CharacterAttributePtr;
private:
	TArray<FCharacterTable*> CacheCharacterTables;
	TArray<FCharacterAttribute*> CacheCharacterAttribute;
};
