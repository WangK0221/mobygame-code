// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobaGameLoginHUD.h"

AMobaGameLoginHUD::AMobaGameLoginHUD()
{

	//static ConstructorHelpers::FClassFinder<UUI_MainScreen> HallMain_BPClass(TEXT("/Game/UI/Game/MainScreen_BP"));
	//MainScreenClass = HallMain_BPClass.Class;

	//static ConstructorHelpers::FObjectFinder<UDataTable> GlobalClientConfiguration_Table(TEXT("/Game/Table/GlobalClientConfiguration"));
	//GlobalClientConfigurationPtr = GlobalClientConfiguration_Table.Object;
}

void AMobaGameLoginHUD::BeginPlay()
{
	Super::BeginPlay();

	//if (MainScreenClass)
	//{
	//	MainScreen = CreateWidget<UUI_MainScreen>(GetWorld(), MainScreenClass);
	//	MainScreen->AddToPlayerScreen(2);
	//}

	//if (GlobalClientConfigurationPtr)
	//{
	//	TArray<FGlobalClientConfiguration*> GlobalClientConfigurations;
	//	GlobalClientConfigurationPtr->GetAllRows(TEXT("Global Client Configuration"), GlobalClientConfigurations);

	//	if (GlobalClientConfigurations.Num())
	//	{
	//		GlobalClientConfiguration = *GlobalClientConfigurations[0];
	//	}
	//}
}
