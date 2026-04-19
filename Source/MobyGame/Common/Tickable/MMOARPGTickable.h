// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Tickable.h"

//?ҪΪ??Ϸ??Ҫ??????ick?????tick ???????? ???ͻ??˿?ܻ??һ֡tick?õ??
class FMMOARPGTickable :public FTickableGameObject
{
public:
	static FMMOARPGTickable* Get();
	static void Destroy();
public:
	virtual void Tick(float DeltaTime);

	virtual TStatId GetStatId() const;

private:

	static FMMOARPGTickable* MMOARPGTickable;
};
