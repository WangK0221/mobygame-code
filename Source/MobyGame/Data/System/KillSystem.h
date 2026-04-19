// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

//??? ?ɾ??ͳ
struct FKillSystem
{
	typedef TFunction<void(const int64&, const int64&)> TKillFunction;

	//ִ????ҵ??ʱ??

	void AddKiller(const int64& InPlayerID);
	bool IsExistPlayer(const int64& InPlayerID);

	void Tick(float DeltaSeconds);

	//???
	void Kill(const int64& InKillerPlayer, const int64& InKilledPlayer);
	void Death(const int64& InKilledPlayer);
private:
	void AddKiller(const int64& InKillerPlayer, const int64& InKilledPlayer);
public:
	FKillSystem();

	//??????ܵ? ????? 
	struct FKillMode
	{
		FKillMode(const int64& InKiller);
		int32 KillNumber;
		const int64 Killer;
		int64 Killed;
	};

	//????????????
	struct FKill
	{
		FKill(const int64& InKillerPlayer, const int64& InKilledPlayer);

		void ResetTime();

		int64 CurrrentKiller;
		int64 CurrrentKilled;
		int64 KillNumber;
		float KillTime;
	};

public:
	TArray<FKillMode> Players;
	TArray<FKill> CurrentKillState;

	//?ɾ?
public:
	int64 Blood;
	TArray<int64> DoubleKills;
	TArray<int64> TripleKills;
	TArray<int64> QuadraKill;
	TArray<int64> PentaKill;
	TArray<int64> Invincible;
	TArray<int64> Legendary;

	//?󶨵ĺ??
public:
	TKillFunction AceFunction;
	TKillFunction BloodFunction;
	TKillFunction KillFunction;
	TKillFunction DoubleKillsFunction;
	TKillFunction TripleKillsFunction;
	TKillFunction QuadraKillFunction;
	TKillFunction PentaKillFunction;
	TKillFunction InvincibleFunction;
	TKillFunction LegendaryFunction;
};

FORCEINLINE bool operator==(const FKillSystem::FKill& Lhs, const FKillSystem::FKill& Rhs)
{
	return Rhs.CurrrentKiller == Lhs.CurrrentKiller;
}
FORCEINLINE bool operator==(const FKillSystem::FKill& Lhs, const int64& Rhs)
{
	return Lhs.CurrrentKiller == Rhs;
}

FORCEINLINE bool operator==(const FKillSystem::FKillMode& Lhs, const FKillSystem::FKillMode& Rhs)
{
	return Rhs.Killer == Lhs.Killer;
}
