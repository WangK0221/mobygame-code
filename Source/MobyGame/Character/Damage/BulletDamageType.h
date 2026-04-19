// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/DamageType.h"
#include "BulletDamageType.generated.h"

/**
 * 
 */
UCLASS()
class MOBYGAME_API UBulletDamageType : public UDamageType
{
	GENERATED_BODY()
	
public:
	UBulletDamageType();

	const struct FSlotAttribute* SlotData;
};
