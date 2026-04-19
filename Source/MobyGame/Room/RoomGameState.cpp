// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "RoomGameState.h"
#include "RoomGameMode.h"
#include "Net/UnrealNetwork.h"

ARoomGameState::ARoomGameState()
{
	PrimaryActorTick.bCanEverTick = true;//???tick

	bStartCountDown = false;
}

void ARoomGameState::BeginPlay()
{
	Super::BeginPlay();

	if (GetWorld()->IsNetMode(NM_DedicatedServer))
	{
		//??????
		MobaGameStartSystem.Init(GetWorld());
	}
	else
	{
		RoomSpawPositionSystem.Init(GetWorld());
	}
}

void ARoomGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty >& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ARoomGameState,bStartCountDown);
}

ACharacter* ARoomGameState::SpawnCharacter(TSubclassOf<APawn> InClass, int32 InCharacterID, int32 InSkinID, int32 InUserID, bool bMain)
{
	return RoomSpawPositionSystem.SpawnCharacter(InClass, InCharacterID, InSkinID, InUserID, bMain);
}

void ARoomGameState::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bStartCountDown)
	{
		if (GetWorld() && GetWorld()->IsNetMode(NM_DedicatedServer))
		{
			MobaGameStartSystem.Tick(DeltaTime);
		}
	}
}

float ARoomGameState::GetMobaRoomGameTime()const
{
	return MobaGameStartSystem.GetTime();
}

void ARoomGameState::StartCountDown()
{
	bStartCountDown = true;
}

void ARoomGameState::ClearRoom()
{
	if (ARoomGameMode *InGameMode = GetWorld()->GetAuthGameMode<ARoomGameMode>())
	{
		InGameMode->AllPlayerCheckOutRequests();
	}
}
