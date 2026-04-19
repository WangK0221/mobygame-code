// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobaGameHallHUD.h"
#include "../UI/Hall/UI_HallMain.h"

AMobaGameHallHUD::AMobaGameHallHUD()
{
	static ConstructorHelpers::FClassFinder<UUI_HallMain> HallMain_BPClass(TEXT("/Game/UI/Hall/UI_HallMain_BP"));
	HallMainClass = HallMain_BPClass.Class;
}

void AMobaGameHallHUD::BeginPlay()
{
	Super::BeginPlay();

	if (HallMainClass)
	{
		HallMain = CreateWidget<UUI_HallMain>(GetWorld(), HallMainClass);
		HallMain->AddToPlayerScreen(2);
	}
}
