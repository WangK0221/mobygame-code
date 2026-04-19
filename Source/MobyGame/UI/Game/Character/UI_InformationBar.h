// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI_HealthBar.h"
#include "UI_InformationBar.generated.h"

class UProgressBar;
class UTextBlock;
/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_InformationBar : public UUI_HealthBar
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Title;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Lv;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* Mana;

public:

	virtual void NativeConstruct() override;

	void SetTitle(const FString &Msg);
	void SetLv(int32 InLv);
	void SetMana(float InPercentage);
};
