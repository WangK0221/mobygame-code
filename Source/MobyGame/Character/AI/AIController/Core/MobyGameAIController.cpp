// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobyGameAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "ThreadManage.h"

AMobyGameAIController::AMobyGameAIController()
{
	//static ConstructorHelpers::FObjectFinder<UBehaviorTree> Behavior_Tree(TEXT("/Game/TopDownCPP/AI/ABH"));
	//BTAsset = Behavior_Tree.Object;
	HomePoint = FVector::ZeroVector;
	bStopAttackTarget = false;
}

void AMobyGameAIController::InitContorller()
{
	if (BTAsset)
	{
		RunBehaviorTree(BTAsset);
	}

	//if (BTAsset)
	//{
	//	if (UBehaviorTree* NewBTAsset = NewObject<UBehaviorTree>(this, UBehaviorTree::StaticClass(), NAME_None, RF_NoFlags, BTAsset))
	//	{
	//		RunBehaviorTree(NewBTAsset);
	//	}
	//}
}

void AMobyGameAIController::NormalAttack(TWeakObjectPtr<AMobyGameCharacter> InTarget)
{
	if (AMobyGameCharacter* ContorllerPawn = Cast<AMobyGameCharacter>(GetPawn()))
	{
		ContorllerPawn->NormalAttack(InTarget);
	}
}

void AMobyGameAIController::ClearMission()
{
	SetTargetForce(NULL);
	SimpleMoveToLocation(GetPawn()->GetActorLocation());
}

void AMobyGameAIController::BeginPlay()
{
	Super::BeginPlay();

	if (GetLocalRole() == ENetRole::ROLE_Authority)
	{
		GThread::Get()->GetCoroutines().BindUObject(0.5f, this, &AMobyGameAIController::InitContorller);
	}
}

void AMobyGameAIController::SimpleMoveToLocation(const FVector& InNewLocation)
{
	if (GetBlackboardComponent())
	{
		SetTargetForce(NULL);
		GetBlackboardComponent()->SetValueAsVector("Location", InNewLocation);
	}
}

FVector AMobyGameAIController::GetGoalLocation()
{
	if (GetBlackboardComponent())
	{
		return GetBlackboardComponent()->GetValueAsVector("Location");
	}

	return FVector::ZeroVector;
}

AMobyGameCharacter* AMobyGameAIController::FindTarget()
{
	return NULL;
}

AMobyGameCharacter* AMobyGameAIController::GetTarget()
{
	if (GetBlackboardComponent())
	{
		return Cast<AMobyGameCharacter>(GetBlackboardComponent()->GetValueAsObject("Target"));
	}

	return NULL;
}

AMobyGameCharacter* AMobyGameAIController::GetMissionTarget()
{
	return NULL;
}

void AMobyGameAIController::SetStopAttack(bool bNewStop)
{
	bStopAttackTarget = bNewStop;
}

void AMobyGameAIController::SetTargetForce(AMobyGameCharacter* InTarget)
{
	if (!bStopAttackTarget)
	{
		if (GetBlackboardComponent())
		{
			GetBlackboardComponent()->SetValueAsObject("Target", InTarget);
		}
	}
}

void AMobyGameAIController::StopAttackRot(bool bAttackRot)
{
	if (GetBlackboardComponent())
	{
		GetBlackboardComponent()->SetValueAsBool("bStopRot", bAttackRot);
	}
}
