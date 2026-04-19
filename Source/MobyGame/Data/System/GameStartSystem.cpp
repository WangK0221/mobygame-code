// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "GameStartSystem.h"
#include "MobyGame/MobyGameInstance.h"
#include "MobyGame/Room/RoomGameState.h"
#include "MobyGame/MobaMacroType.h"

FMobaGameStartSystem::FMobaGameStartSystem()
	:World(NULL)
	,Time(RoomCountdown)
	, bStopTick(false)
{

}

void FMobaGameStartSystem::Init(UWorld* InWorld)
{
	World = InWorld;
}

void FMobaGameStartSystem::Tick(float DeltaSeconds)
{
	if (!bStopTick)
	{
		Time -= DeltaSeconds;
		if (Time <= 0.f)
		{
			bStopTick = true;
			if (World)
			{
				if (IsAllow())
				{
					World->ServerTravel(TEXT("GardenMap"));
				}
				else
				{
					if (ARoomGameState* InGameState = World->GetGameState<ARoomGameState>())
					{
						InGameState->ClearRoom();
					}
				}
			}
		}
	}
}

bool FMobaGameStartSystem::IsAllow()
{
	if (World)
	{
		if (UMobyGameInstance* InGameInstance = World->GetGameInstance<UMobyGameInstance>())
		{
			return	InGameInstance->IsAllowToNextMap() &&		//???????????ķ???ͼ
					InGameInstance->IsAllowTeams() &&			//???ǲ???????
					InGameInstance->IsAllowCharacterTeams();	//???ǲ??ѡ?????
		}
	}

	return false;
}
