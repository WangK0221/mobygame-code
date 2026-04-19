// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../../../Core/UI_CoreBase.h"
#include "UI_PlayerEquipment.generated.h"

/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_PlayerEquipment : public UUI_CoreBase
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_PlayerEquiElement> PlayerEquiElementClass;
	
};
