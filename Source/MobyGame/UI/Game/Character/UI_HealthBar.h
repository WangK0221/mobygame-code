// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../../UI/Core/UI_Base.h"
#include "UI_HealthBar.generated.h"

class UProgressBar;
class UUI_Buff;
/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_HealthBar : public UUI_Base
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	UProgressBar* Health;

	UPROPERTY(meta = (BindWidget))
	UUI_Buff* Buff;

public:
	UUI_HealthBar(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	//Tick
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	void SetHealth(float InPercentage);

	void SetColor(const FLinearColor &InColor);

	UFUNCTION()
	void BindDelegate();

	void RemoveDelegate();

	void SetPlayerID(int64 InPlayerID);

	int64 GetPlayerID();

	UFUNCTION()
	void UpdateCD(int64 InPlayerID, int32 InSlotID, float MaxCD);

	UFUNCTION()
	void EndUpdateCD(int64 InPlayerID, int32 InSlotID);

protected:
	int64 PlayerID;
	FDelegateHandle UpdateDelegateHandle;
	FDelegateHandle EndDelegateHandle;
};
