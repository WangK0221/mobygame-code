// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MobyGame/Core/HUDBase.h"
#include "Table/Config/GlobalClientConfiguration.h"
#include "MobyGameHUD.generated.h"

class UUI_MainScreen;
/**
 * 
 */
UCLASS()
class MOBYGAME_API AMobyGameHUD : public AHUDBase
{
	GENERATED_BODY()

public:
	AMobyGameHUD();

	virtual void BeginPlay() override;

	const FGlobalClientConfiguration& GetGlobalClientConfig();
private:
	UPROPERTY()
	UDataTable* GlobalClientConfigurationPtr;

private:
	TSubclassOf<UUI_MainScreen> MainScreenClass;
	UUI_MainScreen* MainScreen;

	UPROPERTY()
	FGlobalClientConfiguration GlobalClientConfiguration;
};
