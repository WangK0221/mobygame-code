// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once
#include "CoreMinimal.h"

class UWorld;
struct FMobaGameStartSystem
{
	FMobaGameStartSystem();

	void Init(UWorld* InWorld);

	void Tick(float DeltaSeconds);

	bool IsAllow();

	FORCEINLINE float GetTime()const { return Time; }

private:
	UWorld* World;

	float Time;
	bool bStopTick;
};
