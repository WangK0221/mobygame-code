// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "BTDecorator_SimpleCooldown.h"
#include "../AIController/Core/MobyGameAIController.h"
#include "../../CharacterInstance/MobyGameCharacter.h"

bool UBTDecorator_SimpleCooldown::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	if (AMobyGameAIController* OwnerController = Cast<AMobyGameAIController>(OwnerComp.GetOwner()))
	{
		if (AMobyGameCharacter* InCharacter = Cast<AMobyGameCharacter>(OwnerController->GetPawn()))
		{
			float* CD = const_cast<float*>(&CoolDownTime);//ȥconst
			if (FCharacterAttribute *InAttr = InCharacter->GetCharacterAttribute())
			{
				*CD = 1 / InAttr->AttackSpeed;
			}
		}
	}

	return Super::CalculateRawConditionValue(OwnerComp, NodeMemory);
}
