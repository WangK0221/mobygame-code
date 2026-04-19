// Copyright (C) RenZhai.2023.All Rights Reserved.


#include "CharacterSpawnPoint.h"

ACharacterSpawnPoint::ACharacterSpawnPoint()
{
	bNetLoadOnClient = false;
	SpawnTime = 30.f;
	SetReplicates(false);	
}
