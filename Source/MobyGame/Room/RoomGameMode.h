// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "MobyGame/Core/MobaGameModeBase.h"
#include "RoomGameMode.generated.h"

enum ESimpleNetErrorType;

/**
 * 
 */
UCLASS()
class MOBYGAME_API ARoomGameMode : public AMobaGameModeBase
{
	GENERATED_BODY()
	
public:
	ARoomGameMode();

	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	void IdentityReplicationRequests();

private:
	virtual void LinkServerInfo(ESimpleNetErrorType InType, const FString& InMsg);

	virtual void RecvProtocol(uint32 ProtocolNumber,class FSimpleChannel* Channel);
};
