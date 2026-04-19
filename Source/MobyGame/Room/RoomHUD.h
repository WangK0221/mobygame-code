// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MobyGame/Core/HUDBase.h"
#include "RoomHUD.generated.h"

/**
 * 
 */
UCLASS()
class MOBYGAME_API ARoomHUD : public AHUDBase
{
	GENERATED_BODY()

	UPROPERTY()
	TSubclassOf<class UUI_SelectMain> SelectMainClass;
public:

	ARoomHUD();

	virtual void BeginPlay() override;

private:

	UUI_SelectMain* SelectMain;
};
