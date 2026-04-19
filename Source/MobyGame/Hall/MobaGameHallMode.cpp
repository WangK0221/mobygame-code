// Copyright (C) RenZhai.2023.All Rights Reserved.


#include "MobaGameHallMode.h"
#include "MobaGameHallPawn.h"
#include "MobaGameHallHUD.h"
#include "MobaGameHallPlayerController.h"

AMobaGameHallMode::AMobaGameHallMode()
{
	DefaultPawnClass = AMobaGameHallPawn::StaticClass();
	HUDClass = AMobaGameHallHUD::StaticClass();
	PlayerControllerClass = AMobaGameHallPlayerController::StaticClass();
}
