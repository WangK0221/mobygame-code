// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

class ACharacterSpawnPoint;
class AMobyGameCharacter;

//С???? ?ɾ??ͳ
struct FGeneratorSystem
{
	typedef FGeneratorSystem Super;

	FGeneratorSystem();
	virtual ~FGeneratorSystem() {}

	virtual void Tick(float DeltaSeconds);

public:
	void SetWorld(UWorld* InWorld);
	FORCEINLINE UWorld* GetWorld() { return World; }

protected:
	AMobyGameCharacter* Spawn(APawn* InPawn,int64 InPlayerID,int32 InCharacterID, const FVector& InLocation, ETeamType Type,int32 InCurrentLv = 1);

private:
	UWorld* World;

	int32 CurrentLv;
};
