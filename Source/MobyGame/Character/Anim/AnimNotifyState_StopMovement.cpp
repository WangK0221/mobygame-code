// Copyright (C) RenZhai.2023.All Rights Reserved.


#include "AnimNotifyState_StopMovement.h"
#include "../CharacterInstance/MobyGameCharacter.h"

void UAnimNotifyState_StopMovement::NotifyBegin(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	float FrameDeltaTime,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, FrameDeltaTime, EventReference);

	if (AMobyGameCharacter* Character = Cast<AMobyGameCharacter>(MeshComp->GetOuter()))
	{
		if (Character->GetWorld()->IsNetMode(NM_DedicatedServer))
		{
			Character->ResetSpeed(0.f);
		}
	}
}

void UAnimNotifyState_StopMovement::NotifyEnd(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (AMobyGameCharacter* Character = Cast<AMobyGameCharacter>(MeshComp->GetOuter()))
	{
		if (Character->GetWorld()->IsNetMode(NM_DedicatedServer))
		{
			Character->ResetSpeed(INDEX_NONE);
		}
	}
}
