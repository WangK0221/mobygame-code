//Copyright (C) RenZhai.2022.All Rights Reserved.
#include "HUDBase.h"
#include "UMG/UI_GamePrintf.h"
#include "SimpleRuntimeGamePrintingBPLibrary.h"

AHUDBase::AHUDBase()
{
	static ConstructorHelpers::FClassFinder<UUI_GamePrintf> GamePrintf_BPClass(TEXT("/Game/UIPrint/UI_GamePrintf_BP"));
	GamePrintfClass = GamePrintf_BPClass.Class;
}

void AHUDBase::BeginPlay()
{
	Super::BeginPlay();

}

void AHUDBase::Print(const FText& InContent, const FString& InColor)
{
	if (GamePrintfClass)
	{
		SimpleRuntimeGamePrinting::FPrintSlot PrintSlot;

		PrintSlot.AddSlot()
		.Color(InColor)
		[
			InContent.ToString()
		];

		USimpleRuntimeGamePrintingBPLibrary::GamePrint(
			GetWorld(),
			GamePrintfClass,
			PrintSlot);
	}
}

void AHUDBase::LogPrint(const FText& InContent)
{
	Print(InContent,"white");
}

void AHUDBase::ErrorPrint(const FText& InContent)
{
	Print(InContent, "Red");
}

void AHUDBase::WarningPrint(const FText& InContent)
{
	Print(InContent, "yellow");
}

void AHUDBase::CommonPrint(const FText& InContent)
{
	Print(InContent, "gray");
}