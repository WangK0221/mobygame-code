// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "SimpleNetChannelType.h"
#include "MobyNetDataStruct.h"
#include "MobyGameType.generated.h"

UENUM()
enum class EWindowsMsgProtocol :uint8
{
	GAME_QUIT = 11,
	OPEN_HALL,
};

UENUM()
enum class ETeamType : uint8
{
	TEAM_RED = 0,
	TEAM_BLUE,
	TEAM_NEUTRAL,
	TEAM_INVALID,
};

UENUM()
enum class ECharacterType : uint8
{
	PLAYER						UMETA(DisplayName = "Player"),

	//????
	REMOTE_MINION				UMETA(DisplayName = "Remote Minion"),
	WARRIOR_MINION				UMETA(DisplayName = "Warrior Minion"),
	BIG_MINION					UMETA(DisplayName = "Big Minion"),
	SUPER_MINION				UMETA(DisplayName = "Super Minion"),

	//???
	FIRST_CLASS_TURRETS			UMETA(DisplayName = "First Class Tower"),
	SECONDARY_DEFENSE_TOWER		UMETA(DisplayName = "Secondary Defense Tower"),
	HIGHLAND_DEFENSE_TOWER		UMETA(DisplayName = "Highland Defense Tower"),
	BASE_TOWER					UMETA(DisplayName = "Base Tower"),

	//ˮ???
	CRYSTAL_TOWER				UMETA(DisplayName = "Crystal Tower"),
	MAIN_CRYSTAL_TOWER			UMETA(DisplayName = "Main Crystal Tower"),

	//Ұ????
	WILD_MONSTER				UMETA(DisplayName = "Wild Monster"),
	WILD_BOSS_MONSTER			UMETA(DisplayName = "Wild Boss"),

	//???
	BOSS_SHOP					UMETA(DisplayName = "Boss Shop"),

	//Ѫ??
	BLOOD_POOL					UMETA(DisplayName = "Blood Pool"),

	//?Ѫ??
	EYE_POOL					UMETA(DisplayName = "Eye Pool"),
};

UENUM(BlueprintType)
enum class EBulletType :uint8
{
	BULLET_ATTACK  UMETA(DisplayName = "Attack"),
	BULLET_DEFENCE UMETA(DisplayName = "Defence"),
	BULLET_GAIN    UMETA(DisplayName = "Gain"),
};

UENUM(BlueprintType)
enum class EBulletAttackType :uint8
{
	BULLET_NONE			 UMETA(DisplayName = "None"),//?????κ????

	BULLET_DIRECT_LINE	 UMETA(DisplayName = "Direct Line"),	//????ֱ?????
	BULLET_LINE			 UMETA(DisplayName = "Line"),	//?Ǹ???ͣ????ǹ?????
	BULLET_TRACK_LINE	 UMETA(DisplayName = "Track Line"),	//?????
	BULLET_TRACK_LINE_SP UMETA(DisplayName = "Track Line sp"),	//?????
	BULLET_RANGE_LINE	 UMETA(DisplayName = "Range Line"),	//??Χ???????????
	BULLET_RANGE		 UMETA(DisplayName = "Range"),	//??Χ????????????
	BULLET_CHAIN		 UMETA(DisplayName = "Chain"),	//?????????˺???;
};

UENUM(BlueprintType)
enum class ESkillEffectType :uint8
{
	EFFECT_NONE		UMETA(DisplayName = "None"),
	EFFECT_STRIKE	UMETA(DisplayName = "Strike"),		//?? (??һ?ξ?룬???޷?????)
	EFFECT_VERTIGO  UMETA(DisplayName = "Vertigo"),		//ѣ? (ѣ?һ????䣬???޷?ʹ???? ???ʹ?????ת)
	EFFECT_SILENT	UMETA(DisplayName = "Silent"),		//??? (???һ?ξ?룬???޷?ʹ????)
	EFFECT_LIMIT	UMETA(DisplayName = "Limit"),		//??  (??һ?ξ?룬???޷????)
};

UENUM(BlueprintType)
enum class ERoadType :uint8
{
	ROAD_UP		UMETA(DisplayName = "UP"),
	ROAD_MID	UMETA(DisplayName = "Mid"),
	ROAD_DOWN	UMETA(DisplayName = "Down"),
};

//?????
struct FGateInfo
{
	FGateInfo()
	{
		FMemory::Memset(Name, 0, 20);
	}

	FGateInfo(const FSimpleAddr& InAddr, char* InName, int32 NameLen)
		:Addr(InAddr)
	{
		FMemory::Memset(Name, 0, 20);
		FMemory::Memcpy(Name, InName, NameLen);
	}

	FSimpleAddr Addr;
	char Name[20];
};

USTRUCT(BlueprintType)
struct FMobaTeamInfo
{
	GENERATED_USTRUCT_BODY()

	FMobaTeamInfo()
		:Team(ETeamType::TEAM_BLUE)
		,CharacterID(INDEX_NONE)
		,SkinID(INDEX_NONE)
	{}

	UPROPERTY()
	ETeamType Team;

	UPROPERTY()
	int32 CharacterID;

	UPROPERTY()
	int32 SkinID;

	//??????Ϣ
	UPROPERTY()
	FNetUserInfo UserInfo;
};
