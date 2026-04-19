// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../Core/UI_MainBase.h"
#include "UI_SelectMain.generated.h"

struct FSelectMainInfoStyle
{
	uint8 bSkillIintroduction : 1;

	FSelectMainInfoStyle()
		:bSkillIintroduction(false)
	{}
};

class UUI_RoomCountDown;

class UUI_CharacterPool;
class UUI_CharacterSkill;
class UUI_CharacterSkinList;

UCLASS()
class MOBYGAME_API UUI_SelectMain : public UUI_MainBase
{
	GENERATED_BODY()

	//UPROPERTY(meta = (BindWidget))
	//UUI_SkillIintroduction *SkillIintroduction;

	UPROPERTY(meta = (BindWidget))
	UUI_RoomCountDown *RoomCountDown;

	UPROPERTY(meta = (BindWidget))
	UUI_CharacterSkill	*CharacterSkillByKeyQ;

	UPROPERTY(meta = (BindWidget))
	UUI_CharacterSkill	 *CharacterSkillByKeyW;

	UPROPERTY(meta = (BindWidget))
	UUI_CharacterSkill	 *CharacterSkillByKeyE;

	UPROPERTY(meta = (BindWidget))
	UUI_CharacterSkill	 *CharacterSkillByKeyR;

	UPROPERTY(meta = (BindWidget))
	UUI_CharacterSkill	 *CharacterSkillPassive;

	UPROPERTY(meta = (BindWidget))
	UUI_CharacterPool	 *CharacterPool;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_CharacterSkinElement> CharacterSkinElementClass;

	UPROPERTY(meta = (BindWidget))
	UUI_CharacterSkinList *SkinList;

	FSelectMainInfoStyle SelectMainInfoStyle;

public:
	UUI_SelectMain(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct();

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime)override;
	
	void OpenSkillIintroduction();

	void InitSkin();

	void CloseSkillIintroduction();

	FORCEINLINE void SetSelectCharInfoID(int32 NewID) { CurrentCharacterInfoID = NewID; }

private:
	virtual void RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel);

	virtual void CancelMatchResponses(EMatchCancellationType MatchCancellationType);

private:

	int32 SelectCharacter;

	int32 CurrentCharacterInfoID;
};
