// Copyright (C) RenZhai.2023.All Rights Reserved.


#include "MobyGameMonsterCharacter.h"
#include "../AI/AIController/MonsterAIController.h"
#include "ThreadManage.h"

float AMobyGameMonsterCharacter::TakeDamage(float Damage, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (GetLocalRole() == ROLE_Authority)//if (GetWord()->IsServer())
	{
		if (AMobyGameCharacter* DamageCauserCharacter = Cast<AMobyGameCharacter>(DamageCauser))
		{
			if (AMonsterAIController* MonsterController = Cast<AMonsterAIController>(GetController()))
			{
				if (!MonsterController->FindTarget())
				{
					MonsterController->SetTargetForce(DamageCauserCharacter);
				}		
			}
		}
	}

	return Super::TakeDamage(Damage, DamageEvent, EventInstigator, DamageCauser);
}

void AMobyGameMonsterCharacter::InitCharacter()
{
	Super::InitCharacter();
}
