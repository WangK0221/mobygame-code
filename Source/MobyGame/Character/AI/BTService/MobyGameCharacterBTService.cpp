// Copyright (C) RenZhai.2023.All Rights Reserved.


#include "MobyGameCharacterBTService.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Float.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Bool.h"
#include "../AIController/Core/MobyGameAIController.h"
#include "BehaviorTree/BlackboardComponent.h"

void UMobyGameCharacterBTService::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	if (BlackBoardKey_Target.SelectedKeyType == UBlackboardKeyType_Object::StaticClass() && 
		BlackBoardKey_Distance.SelectedKeyType == UBlackboardKeyType_Float::StaticClass() && 
		BlackBoardKey_Location.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass() && 
		BlackBoardKey_Death.SelectedKeyType == UBlackboardKeyType_Bool::StaticClass())
	{
		if (AMobyGameAIController* OwnerController = Cast<AMobyGameAIController>(OwnerComp.GetOwner()))
		{
			if (AMobyGameCharacter* OwnerCharacter = Cast<AMobyGameCharacter>(OwnerController->GetPawn()))
			{	
				if (UBlackboardComponent* MyBlackBoard = OwnerComp.GetBlackboardComponent())
				{
					MyBlackBoard->SetValueAsBool(BlackBoardKey_Death.SelectedKeyName, OwnerCharacter->IsDie());
					if (OwnerCharacter->IsDie())
					{
						return;
					}

					AMobyGameCharacter* InTarget = Cast<AMobyGameCharacter>(MyBlackBoard->GetValueAsObject(BlackBoardKey_Target.SelectedKeyName));
					float RangeAttack = OwnerCharacter->GetCharacterAttribute()->RangeAttack;

					auto IsMissionTarget = [&]()->bool
					{
						if (OwnerController->GetMissionTarget())
						{
							if (InTarget == OwnerController->GetMissionTarget())
							{
								return true;
							}
						}

						return false;
					};

					if (!IsMissionTarget())
					{
						if (!InTarget || InTarget->IsDie())
						{
							InTarget = OwnerController->FindTarget();
							if (InTarget)
							{
								MyBlackBoard->SetValueAsObject(BlackBoardKey_Target.SelectedKeyName, InTarget);
							}
						}
					}
					else
					{
						InTarget = OwnerController->FindTarget();
						if (InTarget)
						{
							if (!IsMissionTarget())
							{
								float Distance = FVector::Dist(InTarget->GetActorLocation(), OwnerCharacter->GetActorLocation());
								if (Distance > RangeAttack)
								{
									InTarget = OwnerController->GetMissionTarget();
								}
							}
						}

						MyBlackBoard->SetValueAsObject(BlackBoardKey_Target.SelectedKeyName, InTarget);
					}
					
					float Distance = 999999.0f;
					auto CheckRangeAttack = [&]()
					{
						if (Distance > RangeAttack)
						{
							MyBlackBoard->SetValueAsVector(BlackBoardKey_Location.SelectedKeyName, InTarget->GetActorLocation());
						}
						else
						{
							//ƫ???????ת??
							FVector D = InTarget->GetActorLocation() - OwnerCharacter->GetActorLocation();
						//	D.Normalize();
							D.GetSafeNormal();
							FVector Pos = OwnerCharacter->GetActorLocation() + D * 20;
							MyBlackBoard->SetValueAsVector(BlackBoardKey_Location.SelectedKeyName, Pos);
						}
					};

					if (InTarget)
					{
						Distance = FVector::Dist(InTarget->GetActorLocation(), OwnerCharacter->GetActorLocation());
						if (IsMissionTarget())
						{
							CheckRangeAttack();
						}
						else
						{
							if (Distance > 500.f)
							{
								OwnerController->SetTargetForce(NULL);
								Distance = 999999.0f;
							}
							else
							{
								CheckRangeAttack();
							}
						}			
					}

					MyBlackBoard->SetValueAsFloat(BlackBoardKey_Distance.SelectedKeyName, Distance);
				}
			}
		}
	}
}

void UMobyGameCharacterBTService::InitializeFromAsset(UBehaviorTree& Asset)
{
	Super::InitializeFromAsset(Asset);

	if (UBlackboardData* BBAsset = GetBlackboardAsset())
	{
		BlackBoardKey_Target.ResolveSelectedKey(*BBAsset);
		BlackBoardKey_Distance.ResolveSelectedKey(*BBAsset);	
		BlackBoardKey_Location.ResolveSelectedKey(*BBAsset);
		BlackBoardKey_Death.ResolveSelectedKey(*BBAsset);
	}
}
