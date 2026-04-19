// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MobaGameLoginGameMode.generated.h"

UCLASS(minimalapi)
class AMobaGameLoginGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMobaGameLoginGameMode();

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Called every frame
	virtual void Tick(float DeltaTime) override;
};



