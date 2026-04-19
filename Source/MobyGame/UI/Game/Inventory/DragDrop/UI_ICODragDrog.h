// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../../Core/UI_Base.h"
#include "UI_ICODragDrog.generated.h"

class UImage;
/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_ICODragDrog : public UUI_Base
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	UImage *ICON;

public:

	void DrawICON(UTexture2D *InICON);
};
