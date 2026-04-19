// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once
#include "CoreMinimal.h"

class ACharacter;
struct FPlayerPosition
{
	FPlayerPosition();

	int32 CharacterID;
	int32 UserID;
	FVector SpawnLocation;

	//???????ָ?
	//TWeakObjectPtr
	ACharacter* CurrentCharacter;
};

struct FRoomSpawPositionSystem
{
	FRoomSpawPositionSystem();

	void Init(UWorld *InWorld);

	ACharacter* SpawnCharacter(TSubclassOf<APawn> InClass, int32 InCharacterID,int32 InSkinID,int32 InUserID, bool bMain);

protected:
	FPlayerPosition MainPosition;//??????????
	TArray<FPlayerPosition> PlayerPositions;
	UWorld* World;
};
