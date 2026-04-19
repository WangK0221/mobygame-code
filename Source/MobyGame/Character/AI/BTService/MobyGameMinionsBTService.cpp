// Copyright (C) RenZhai.2023.All Rights Reserved.


#include "MobyGameMinionsBTService.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Float.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Bool.h"
#include "../AIController/MinionsAIController.h"
#include "BehaviorTree/BlackboardComponent.h"

void UMobyGameMinionsBTService::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	if (BlackBoardKey_Target.SelectedKeyType == UBlackboardKeyType_Object::StaticClass() && 
		BlackBoardKey_Distance.SelectedKeyType == UBlackboardKeyType_Float::StaticClass() && 
		BlackBoardKey_Location.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass() && 
		BlackBoardKey_Death.SelectedKeyType == UBlackboardKeyType_Bool::StaticClass())
	{
		if (AMinionsAIController* OwnerController = Cast<AMinionsAIController>(OwnerComp.GetOwner()))
		{
			if (AMobyGameCharacter* OwnerCharacter = Cast<AMobyGameCharacter>(OwnerController->GetPawn()))
			{	
				if (UBlackboardComponent* MyBlackBoard = OwnerComp.GetBlackboardComponent())
				{
					MyBlackBoard->SetValueAsBool(BlackBoardKey_Death.SelectedKeyName, OwnerCharacter->IsDie());
					if (OwnerCharacter->IsDie()) //???Լ???
					{
						return;
					}

					AMobyGameCharacter* InTarget = Cast<AMobyGameCharacter>(MyBlackBoard->GetValueAsObject(BlackBoardKey_Target.SelectedKeyName));
					
					//????
					float RangeAttack = 1000.f;
					if (FCharacterAttribute *InAttribute = OwnerCharacter->GetCharacterAttribute())
					{
						RangeAttack = InAttribute->RangeAttack;
					}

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

					if (!InTarget || InTarget->IsDie())
					{
						InTarget = OwnerController->FindTarget();
					}
					else
					{
						if (OwnerController->CheckRange())
						{
							if (InTarget == NULL || IsMissionTarget())
							{
								InTarget = OwnerController->FindTarget();
							}
						}
					}

					//???Ƿ????
					if (InTarget)
					{
						if (!IsMissionTarget())
						{
							float Distance = FVector::Dist(InTarget->GetActorLocation(), OwnerCharacter->GetActorLocation());
							if (Distance > 500.f)
							{
								InTarget = OwnerController->FindTarget();
							}
						}
					}

					MyBlackBoard->SetValueAsObject(BlackBoardKey_Target.SelectedKeyName, InTarget);
					
					float Distance = 999999.0f;
					auto LocateTarget = [&]()
					{
						if (Distance > RangeAttack)
						{
							MyBlackBoard->SetValueAsVector(BlackBoardKey_Location.SelectedKeyName, InTarget->GetActorLocation());
						}
						else
						{
							//ƫ???????ת??
							FVector D = InTarget->GetActorLocation() - OwnerCharacter->GetActorLocation();
							D.GetSafeNormal();
							FVector Pos = OwnerCharacter->GetActorLocation() + D * 20;
							MyBlackBoard->SetValueAsVector(BlackBoardKey_Location.SelectedKeyName, Pos);
						}
					};

					if (InTarget)
					{
						Distance = FVector::Dist(InTarget->GetActorLocation(), OwnerCharacter->GetActorLocation());
						LocateTarget();
					}

					MyBlackBoard->SetValueAsFloat(BlackBoardKey_Distance.SelectedKeyName, Distance);
				}
			}
		}
	}
}

void UMobyGameMinionsBTService::InitializeFromAsset(UBehaviorTree& Asset)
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
