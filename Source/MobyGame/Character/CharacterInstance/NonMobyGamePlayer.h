// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MobyGameCharacter.h"
#include "NonMobyGamePlayer.generated.h"

/**
 * 
 */
UCLASS()
class MOBYGAME_API ANonMobyGamePlayer : public AMobyGameCharacter
{
	GENERATED_BODY()
	
public:
	virtual void Die();
};
