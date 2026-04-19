// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../Core/UI_CoreBase.h"
#include "UI_LinkRoomMain.generated.h"

/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_LinkRoomMain : public UUI_CoreBase
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct();

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime)override;
	
};
