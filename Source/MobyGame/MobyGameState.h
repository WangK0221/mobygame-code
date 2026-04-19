// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Core/MobyGameStateTable.h"
#include "Data/System/KillSystem.h"
#include "Data/System/MinionsSystem.h"
#include "Data/System/MonsterSystem.h"
#include "Data/System/PlayerSystem.h"
#include "Data/System/TurretsSystem.h"
#include "MobyGameState.generated.h"

enum class ECharacterAttributeType :uint8;
enum class EKillType :uint8;

DECLARE_MULTICAST_DELEGATE_TwoParams(FSimpleEndBuffInfoDelegate, int64, int32)
DECLARE_MULTICAST_DELEGATE_ThreeParams(FSimpleUpdateBuffInfoDelegate, int64, int32, float)
DECLARE_MULTICAST_DELEGATE_OneParam(FSimpleUpdateAttributesDelegate, int64)
DECLARE_MULTICAST_DELEGATE_TwoParams(FSimpleUpdateAttributeDelegate,int64,const ECharacterAttributeType)
/**
 * 
 */
UCLASS()
class MOBYGAME_API AMobyGameState : public AMobyGameStateTable
{
	GENERATED_BODY()

	friend class AMobyGameGameMode;

public:
	FSimpleUpdateAttributesDelegate SimpleUpdateAttributesDelegate;
	FSimpleUpdateAttributeDelegate SimpleUpdateAttributeDelegate;

	//buf
public:
	FSimpleUpdateBuffInfoDelegate	UpdateBuffInfoDelegate;//?ಥ
	FSimpleEndBuffInfoDelegate      EndBuffInfoDelegate;

public:
	AMobyGameState();

	FCharacterAttribute* GetCharacterAttribute(int64 InPlayerID);
	const TMap<int64, FCharacterAttribute>* GetCharacterAttributes();

public:
	void AddCharacterData(int64 PlayerID, int32 CharacterID);
	void RemoveCharacterData(int64 PlayerID);

	void UpdateCharacterAILocation(int64 InPlayerID, const FVector& InLocation);
	void AddCharacterAILocation(int64 InPlayerID, int32 InCharacterID, const FVector& InLocation);
	void RemoveCharacterAILocation(int64 InPlayerID);

	UFUNCTION(BlueprintCallable, BlueprintPure)
	bool GetCharacterAILocation(int64 InPlayerID,FVector &InLocation);

	int32 GetCharacterID(int64 InPlayerID);
	const TArray<FPlayerLocation>& GetPlayerLocations();

public:
	UFUNCTION(NetMulticast, unreliable)
	void ServerCallClientAddBuff(int64 InPlayerID, int32 InSlotID, float MaxCD);

	UFUNCTION(NetMulticast, unreliable)
	void ServerCallClientEndBuff(int64 InPlayerID, int32 InSlotID);

	UFUNCTION(NetMulticast, unreliable)
	void NetMulticastCharacterAttribute(APawn* InPawn, float InValue, const ECharacterAttributeType Type);

protected:
	virtual void BeginPlay() override;

public:
	void Death(const int64& InPlayerID);
	float GetRebornTime(const AMobyGameCharacter* InCharacter);

	void GameOver(const ETeamType VictoryTeam);

	//?Ϸ????
	FORCEINLINE bool IsGameOver() const { return bGameOver; }
	FORCEINLINE bool IsSpawnSuper(const ETeamType TeamType) const 
	{ 
		if (TeamType == ETeamType::TEAM_BLUE)
		{
			return bBlueSpawnSuper;
		}
		else if (TeamType == ETeamType::TEAM_RED)
		{
			return bRedSpawnSuper;
		}

		return false; 
	}

	void SetSpawnSuper(const ETeamType TeamType, bool bNewState);
	//RPC
public:
	void RequestCharacterAttribute(int32 InPlayerID, int32 InUpdatePlayerID,const ECharacterAttributeType Type);

	void RemoveTurret(TWeakObjectPtr<AMobyGameArchitectureCharacter> InTurretsWeakPtr, const ETeamType InType);

public:
	void ResponseCharacterAttribute(int32 InPlayerID, const ECharacterAttributeType Type,float InValue);
	void ResponseCharacterAttributes(int64 InPlayerID,const FCharacterAttribute &InAttr);

	void SettlementDeath(const int64& InKillPlayerID, const int64& InKilledPlayerID);

	bool IsPlayer(const int64 &InPlayerID);

protected:
	virtual void GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const override;

protected:
	void IterationTeamKillNumber(ETeamType Type);

protected:
	void UpdateKillMsg(const FKillNetPackage &KillMsg);

	void Kill(const int64& InKillerPlayer, const int64& InKilledPlayer, EKillType InType);
	void SerialKill(const int64& InKillerPlayer, const int64& InKilledPlayer, EKillType InType);
	void AchievementKill(const int64& InKillerPlayer, EKillType InType);

private:
	UPROPERTY(Replicated)
	TArray<FPlayerLocation> PlayerLocation;

	//???ڷ?? ????ǵĽ??????????ͻ??˾?ǻ???
	UPROPERTY()
	TMap<int64,FCharacterAttribute> CharacterAttributes;

	FKillSystem KillSystem;
	FMinionsSystem MinionsSystem;
	FMonsterSystem MonsterSystem;
	FPlayerSystem PlayerSystem;
	FTurretsSystem TurretsSystem;

	UPROPERTY()
	TMap<ETeamType, int32> TeamKillInfo;

	bool bGameOver;
	bool bRedSpawnSuper;
	bool bBlueSpawnSuper;
};
