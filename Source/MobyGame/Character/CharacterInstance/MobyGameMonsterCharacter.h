// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "NonMobyGamePlayer.h"
#include "MobyGameMonsterCharacter.generated.h"

/**
 * 
 */
UCLASS()
class MOBYGAME_API AMobyGameMonsterCharacter : public ANonMobyGamePlayer
{
	GENERATED_BODY()
	
public:
	virtual void InitCharacter();

protected:
	virtual float TakeDamage(float Damage, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
};
