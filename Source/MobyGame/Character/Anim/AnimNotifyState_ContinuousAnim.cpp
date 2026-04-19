// Copyright (C) RenZhai.2023.All Rights Reserved.


#include "AnimNotifyState_ContinuousAnim.h"
#include "../CharacterInstance/MobyGamePlayerCharacter.h"

UAnimNotifyState_ContinuousAnim::UAnimNotifyState_ContinuousAnim()
{
	bEndContinuousAnim = false;
}

void UAnimNotifyState_ContinuousAnim::NotifyBegin(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	float TotalDuration,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	bEndContinuousAnim = false;
}

void UAnimNotifyState_ContinuousAnim::NotifyEnd(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (!bEndContinuousAnim)
	{
		if (AActor* Character = Cast<AActor>(MeshComp->GetOuter()))
		{
			if (Character->GetWorld()->IsNetMode(NM_DedicatedServer))
			{
				if (AMobyGamePlayerCharacter* NewCharacter = Cast<AMobyGamePlayerCharacter>(MeshComp->GetOuter()))
				{
					if (NewCharacter->bPressSkillKey)
					{				
						NewCharacter->MultCastPlayerAnimMontage(LoopAnim);
					}
					else
					{
						bEndContinuousAnim = true;
						NewCharacter->MultCastPlayerAnimMontage(EndAnim);

						NewCharacter->CallBulletEndOpenFire();
					}
				}
			}
		}
	}
}

void UAnimNotifyState_ContinuousAnim::NotifyTick(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	float FrameDeltaTime,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	if (!bEndContinuousAnim)
	{
		if (AActor* Character = Cast<AActor>(MeshComp->GetOuter()))
		{
			if (Character->GetWorld()->IsNetMode(NM_DedicatedServer))
			{
				if (AMobyGamePlayerCharacter* NewCharacter = Cast<AMobyGamePlayerCharacter>(MeshComp->GetOuter()))
				{
					if (!NewCharacter->bPressSkillKey)
					{
						bEndContinuousAnim = true;
						NewCharacter->MultCastPlayerAnimMontage(EndAnim);

						NewCharacter->CallBulletEndOpenFire();
					}
				}
			}
		}
	}
}
