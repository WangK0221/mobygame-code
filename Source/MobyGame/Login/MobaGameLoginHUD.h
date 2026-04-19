// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MobyGame/Core/HUDBase.h"
#include "MobaGameLoginHUD.generated.h"

UCLASS()
class MOBYGAME_API AMobaGameLoginHUD : public AHUDBase
{
	GENERATED_BODY()

public:

	AMobaGameLoginHUD();

	virtual void BeginPlay() override;

};
