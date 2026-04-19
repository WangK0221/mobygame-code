// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "RoomHUD.h"
#include "../UI/Room/UI_SelectMain.h"

ARoomHUD::ARoomHUD()
{
	static ConstructorHelpers::FClassFinder<UUI_SelectMain> RoomMain_BPClass(TEXT("/Game/UI/Room/UI_SelectMain_BP"));
	SelectMainClass = RoomMain_BPClass.Class;
}

void ARoomHUD::BeginPlay()
{
	Super::BeginPlay();

	if (SelectMainClass)
	{
		SelectMain = CreateWidget<UUI_SelectMain>(GetWorld(), SelectMainClass);
		SelectMain->AddToPlayerScreen(0);
	}
}
