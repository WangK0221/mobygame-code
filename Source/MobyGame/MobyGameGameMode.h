// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MobyGame/Core/MobaGameModeBase.h"
#include "SimpleNetChannelType.h"
#include "MobyGameGameMode.generated.h"

UCLASS(minimalapi)
class AMobyGameGameMode : public AMobaGameModeBase
{
	GENERATED_BODY()

public:
	AMobyGameGameMode();

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	void PlayerLogin(APlayerController* NewPlayer,int32 InPlayerID);
	void DSEnterGameMap();

protected:
	virtual void PostLogin(APlayerController* NewPlayer);
	virtual void Logout(AController* Exiting) override;

protected:
	virtual void RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel);

	virtual void LinkServerInfo(ESimpleNetErrorType InType, const FString& InMsg);

protected:
	float RoomCountTime;
};



