// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "GeneratorSystem.h"
#include "../../../Character/Item/CharacterSpawnPoint.h"
#include "../../../Common/MethodUnit.h"

FGeneratorSystem::FGeneratorSystem()
	: World(NULL)
{

}



void FGeneratorSystem::Tick(float DeltaSeconds)
{
	
}

void FGeneratorSystem::SetWorld(UWorld* InWorld)
{
	World = InWorld;
}

AMobyGameCharacter* FGeneratorSystem::Spawn(APawn *InPawn,int64 InPlayerID,int32 InCharacterID, const FVector& InLocation, ETeamType Type, int32 InCurrentLv)
{
	AMobyGameCharacter* MobyGameCharacter = NULL;
	if (AMobyGameState* InGameState = MethodUnit::GetGameState(GetWorld()))
	{
		const FCharacterTable* InTable = InGameState->GetCharacterTableTemplate(InCharacterID);
		if (InTable)
		{
			if (InTable->CharacterClass)
			{
				FActorSpawnParameters SpawnParameters;
				SpawnParameters.Owner = InPawn;
				SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

				MobyGameCharacter = GetWorld()->SpawnActor<AMobyGameCharacter>(
					InTable->CharacterClass,
					InLocation, 
					FRotator::ZeroRotator,
					SpawnParameters);

				if (MobyGameCharacter)
				{
					MobyGameCharacter->RegisterCharacter(InPlayerID, InCharacterID);
					MobyGameCharacter->SetTeam(Type);
					MobyGameCharacter->SetCharacterType(InTable->CharacterType);
					MobyGameCharacter->MultCastRegisterCharacter(InPlayerID);

					if (FCharacterAttribute* InCharacterAttribute = InGameState->GetCharacterAttribute(InPlayerID))
					{
						for (int32 i = 1; i < InCurrentLv; i++)
						{
							InCharacterAttribute->UpdateLevel();
						}
					}
				}
			}
		}
	}

	return MobyGameCharacter;
}
