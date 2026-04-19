// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Core/MobyGameAIController.h"
#include "MinionsAIController.generated.h"

class UBehaviorTree;
/**
 * 
 */
UCLASS()
class MOBYGAME_API AMinionsAIController : public AMobyGameAIController
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, Category = Tree)
	UBehaviorTree* AIBTAsset;

	AMinionsAIController();

	virtual void InitContorller();

	virtual AMobyGameCharacter* FindTarget();

	virtual AMobyGameCharacter* GetMissionTarget();

	//??
	bool CheckRange();
protected:
	void FindMissionTarget(TArray<AActor*>& OutActors);

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	TWeakObjectPtr<AMobyGameCharacter> MissionTargetPtr;
};
