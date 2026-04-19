// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Core/MobyGameAIController.h"
#include "MonsterAIController.generated.h"


/**
 * 
 */
UCLASS()
class MOBYGAME_API AMonsterAIController : public AMobyGameAIController
{
	GENERATED_BODY()

public:
	AMonsterAIController();

	virtual AMobyGameCharacter* FindTarget();

	// Called every frame.
	virtual void Tick(float DeltaSeconds) override;

	void CheckRange();

};
