// Copyright (C) RenZhai.2023.All Rights Reserved.


#include "MonsterAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Kismet/GameplayStatics.h"

AMonsterAIController::AMonsterAIController()
{
	static ConstructorHelpers::FObjectFinder<UBehaviorTree> MonsterBehavior_Tree(TEXT("/Game/TopDownCPP/AI/Monster/MonsterBH"));
	BTAsset = MonsterBehavior_Tree.Object;
}

AMobyGameCharacter* AMonsterAIController::FindTarget()
{
	if (!GetTarget())
	{
		//??Χ?ͬ?鱻?????????
		//??Χ??
		TArray<AActor*> OutActors;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), AMobyGameCharacter::StaticClass(), OutActors);

		if (AMobyGameCharacter* InOwnerCharacter = Cast<AMobyGameCharacter>(GetPawn()))
		{
			for (auto& Tmp : OutActors)
			{
				if (Tmp != InOwnerCharacter)
				{
					if (AMobyGameCharacter* InCharacter = Cast<AMobyGameCharacter>(Tmp))
					{
						if (!InCharacter->IsDie())
						{
							//һ?
							if (InCharacter->GetTeam() == InOwnerCharacter->GetTeam())
							{
								float Distance = FVector::Dist(Tmp->GetActorLocation(), InOwnerCharacter->GetActorLocation());
								if (Distance <= 1000.f)
								{
									if (AMonsterAIController* MonsterContorller = Cast<AMonsterAIController>(InCharacter->GetController()))
									{
										if (MonsterContorller->GetTarget())
										{
											return MonsterContorller->GetTarget();
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
	else
	{
		return GetTarget();
	}

	return nullptr;
}

void AMonsterAIController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	CheckRange();
}

void AMonsterAIController::CheckRange()
{
	if (GetPawn())
	{
		//??Ұ?ֽ??????̫Զ
		float Distance = FVector::Dist(HomePoint, GetPawn()->GetActorLocation());
		if (Distance >= 1000.f)
		{
			SetTargetForce(NULL);
			SimpleMoveToLocation(HomePoint);
		}
	}
}
