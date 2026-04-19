// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../Core/UI_Base.h"
#include "UI_GameInfo.generated.h"

class UTextBlock;
class UUI_KillInfo;
/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_GameInfo : public UUI_Base
{
	GENERATED_BODY()
	
	//???????
	UPROPERTY(meta = (BindWidget))
	UTextBlock *NumberOfEnemyKilledText;

	//???????
	UPROPERTY(meta = (BindWidget))
	UTextBlock* NumberOfFriendlyKilledText;

	//???????
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TimeText;

	//???????
	UPROPERTY(meta = (BindWidget))
	UUI_KillInfo* KillInfo;

public:
	virtual void NativeConstruct() override;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

protected:
	UFUNCTION()
	void BindDelegate();

private:
	FString GetCurrentCount(float NewTimeCount);
};
