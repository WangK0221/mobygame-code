// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MobyGame/Core/HUDBase.h"
#include "MobaGameHallHUD.generated.h"

/**
 * 
 */
UCLASS()
class MOBYGAME_API AMobaGameHallHUD : public AHUDBase
{
	GENERATED_BODY()
	
public:
	UPROPERTY()
	TSubclassOf<class UUI_HallMain> HallMainClass;

	AMobaGameHallHUD();

	virtual void BeginPlay() override;

private:

	UUI_HallMain *HallMain;
};
