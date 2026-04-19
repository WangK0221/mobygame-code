// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "MobaGameModeBase.generated.h"

enum ESimpleNetErrorType;
class FSimpleNetManage;
class FSimpleChannel;

/**
 * 
 */
UCLASS()
class MOBYGAME_API AMobaGameModeBase : public AGameMode
{
	GENERATED_BODY()
	
public:
	AMobaGameModeBase();

	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	void AllPlayerCheckOutRequests();

public:
	void QuitGame();

protected:
	void BindClientRcv();

	UFUNCTION()
	virtual void LinkServerInfo(ESimpleNetErrorType InType, const FString& InMsg);

	virtual void RecvProtocol(uint32 ProtocolNumber,class FSimpleChannel* Channel);

private:
	FDelegateHandle RecvDelegate;
};
