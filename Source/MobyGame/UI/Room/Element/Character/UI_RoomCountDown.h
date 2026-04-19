// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../../Core/UI_Base.h"
#include "UI_RoomCountDown.generated.h"

class UTextBlock;
class ARoomGameState;

UCLASS()
class MOBYGAME_API UUI_RoomCountDown : public UUI_Base
{
	GENERATED_BODY()

	UPROPERTY(meta = (BindWidget))
	UTextBlock* CountDown;

public:
	virtual void NativeConstruct();

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime)override;

	void InitGameCountTime();

private:
	UPROPERTY()
	TWeakObjectPtr<ARoomGameState> RoomGameStatePtr
		;
	float ClientCountTime;
};
