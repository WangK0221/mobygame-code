// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI_Info.h"
#include "UI_Bar.generated.h"

/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_Bar : public UUI_Info
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;

public:
	UFUNCTION()
	virtual void BindDelegate();
};
