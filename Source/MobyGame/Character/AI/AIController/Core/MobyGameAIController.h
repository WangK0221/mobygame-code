// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "../../../CharacterInstance/MobyGameCharacter.h"
#include "MobyGameAIController.generated.h"

/**
 * 
 */
UCLASS()
class MOBYGAME_API AMobyGameAIController : public AAIController
{
	GENERATED_BODY()

public:
	AMobyGameAIController();

	UFUNCTION()
	virtual void InitContorller();

	void NormalAttack(TWeakObjectPtr<AMobyGameCharacter> InTarget);

	virtual void SetTargetForce(AMobyGameCharacter* InTarget);

	void StopAttackRot(bool bAttackRot);

	virtual void SimpleMoveToLocation(const FVector& InNewLocation);

	FVector GetGoalLocation();

	virtual AMobyGameCharacter* FindTarget();

	AMobyGameCharacter* GetTarget();

	virtual AMobyGameCharacter* GetMissionTarget();

	virtual void SetStopAttack(bool bNewStop);

	void ClearMission();
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	FVector HomePoint;

protected:
	class UBehaviorTree *BTAsset;
	bool bStopAttackTarget;
};
