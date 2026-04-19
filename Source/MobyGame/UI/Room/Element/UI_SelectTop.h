// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../Core/UI_CoreBase.h"
#include "UI_SelectTop.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_SelectTop : public UUI_CoreBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock *CountTime;
	
	float NewTime;

public:
	UUI_SelectTop(const FObjectInitializer& ObjectInitializer);

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime)override;
};
