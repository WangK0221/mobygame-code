// Copyright (C) RenZhai.2023.All Rights Reserved.


#include "AnimNotifyState_StopAttackRot.h"
#include "../AI/AIController/Core/MobyGameAIController.h"

void UAnimNotifyState_StopAttackRot::NotifyBegin(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	float TotalDuration,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp,Animation,TotalDuration,EventReference);

	if (ACharacter* Character = Cast<ACharacter>(MeshComp->GetOuter()))
	{
		if (Character->GetWorld()->IsNetMode(NM_DedicatedServer))
		{
			if (AMobyGameAIController* AIContorller = Cast<AMobyGameAIController>(Character->GetController()))
			{
				AIContorller->StopAttackRot(true);
			}
		}
	}
}

void UAnimNotifyState_StopAttackRot::NotifyEnd(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (ACharacter* Character = Cast<ACharacter>(MeshComp->GetOuter()))
	{
		if (Character->GetWorld()->IsNetMode(NM_DedicatedServer))
		{
			if (AMobyGameAIController* AIContorller = Cast<AMobyGameAIController>(Character->GetController()))
			{
				AIContorller->StopAttackRot(false);
			}
		}
	}
}
