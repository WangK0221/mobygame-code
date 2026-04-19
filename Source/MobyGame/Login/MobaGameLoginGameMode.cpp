// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobaGameLoginGameMode.h"
#include "MobaGameLoginHUD.h"
#include "MobaLoginPawn.h"
#include "MobyGame/Core/PlayerControllerBase.h"

AMobaGameLoginGameMode::AMobaGameLoginGameMode()
{
	HUDClass = AMobaGameLoginHUD::StaticClass();
	DefaultPawnClass = AMobaLoginPawn::StaticClass();
	PlayerControllerClass = APlayerControllerBase::StaticClass();
}
// Called when the game starts or when spawned
void AMobaGameLoginGameMode::BeginPlay()
{
	Super::BeginPlay();

}

// Called every frame
void AMobaGameLoginGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
