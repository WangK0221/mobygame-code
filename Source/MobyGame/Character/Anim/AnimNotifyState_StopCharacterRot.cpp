// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "AnimNotifyState_StopCharacterRot.h"
#include "../CharacterInstance/MobyGameCharacter.h"
#include "ThreadManage.h"

UAnimNotifyState_StopCharacterRot::UAnimNotifyState_StopCharacterRot()
{
	Time = 1.0f;
}

void UAnimNotifyState_StopCharacterRot::NotifyBegin(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	float TotalDuration,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (AMobyGameCharacter* Character = Cast<AMobyGameCharacter>(MeshComp->GetOuter()))
	{
		if (Character->GetWorld()->IsNetMode(NM_DedicatedServer))
		{
			Character->ResetCurrentRot();
			Character->LockRot(false);
		}
	}
}

void UAnimNotifyState_StopCharacterRot::NotifyEnd(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation, 
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (AMobyGameCharacter* Character = Cast<AMobyGameCharacter>(MeshComp->GetOuter()))
	{
		if (Character->GetWorld()->IsNetMode(NM_DedicatedServer))
		{
			GThread::Get()->GetCoroutines().BindLambda(Time, [Character]()
			{
				if (Character)
				{
					Character->LockRot(true);
				}
			});
		}
	}
}
