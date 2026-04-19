//Copyright (C) RenZhai.2022.All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "HUDBase.generated.h"

class UUI_GamePrintf;

UCLASS()
class AHUDBase : public AHUD
{
	GENERATED_BODY()

	UPROPERTY()
	TSubclassOf<UUI_GamePrintf> GamePrintfClass;

public:
	AHUDBase();

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void Print(const FText& InContent,const FString &InColor);
	virtual void LogPrint(const FText &InContent);
	virtual void ErrorPrint(const FText& InContent);
	virtual void WarningPrint(const FText& InContent);
	virtual void CommonPrint(const FText& InContent);
};
