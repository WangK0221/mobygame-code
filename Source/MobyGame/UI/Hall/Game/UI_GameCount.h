// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../Core/UI_CoreBase.h"
#include "UI_GameCount.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_GameCount : public UUI_CoreBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock *MainCount;

	UPROPERTY(meta = (BindWidget))
	UTextBlock *EstmateTime;
	
	UPROPERTY(meta = (BindWidget))
	UButton *CancelButton;

public:
	UUI_GameCount(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct();

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime)override;

	void InitGameCountTime();

	UFUNCTION()
	void CancelMatching();

	void CloseTime();
private:

	float ClientCountTime;
};
