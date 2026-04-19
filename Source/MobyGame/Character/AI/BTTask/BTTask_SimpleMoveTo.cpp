// Copyright (C) RenZhai.2023.All Rights Reserved.


#include "BTTask_SimpleMoveTo.h"

EBTNodeResult::Type UBTTask_SimpleMoveTo::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AcceptableRadius = 950.f;

	return Super::ExecuteTask(OwnerComp, NodeMemory);
}
