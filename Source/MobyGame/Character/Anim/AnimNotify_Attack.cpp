// Copyright (C) RenZhai.2023.All Rights Reserved.


#include "AnimNotify_Attack.h"
#include "../Item/Bullet.h"
#include "../CharacterInstance/MobyGameCharacter.h"
#include "../AI/AIController/Core/MobyGameAIController.h"
#include "../../Common/MethodUnit.h"

UAnimNotify_Attack::UAnimNotify_Attack()
{
	InSocketName = TEXT("OpenFire");
	bCheck = false;
	bSingleTarget = true;
	bBind = false;
	BoxSize = FVector(32.f);
	RelativeLocation = FVector::ZeroVector;
	LiftTime = 4.f;
	SkillID = INDEX_NONE;
	BulletType = EBulletType::BULLET_ATTACK;
#if WITH_EDITORONLY_DATA
	NotifyColor = FColor(196, 142, 255, 255);
#endif // WITH_EDITORONLY_DATA
}

FString UAnimNotify_Attack::GetNotifyName_Implementation() const
{
	if (BulletClass)
	{
		return BulletClass->GetName();
	}
	
	return Super::GetNotifyName_Implementation();
}

void UAnimNotify_Attack::Notify(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!BulletClass)
	{
		return;
	}

	if (AActor* Character = Cast<AActor>(MeshComp->GetOuter()))
	{
		FVector ComponentLocation = MeshComp->GetSocketLocation(InSocketName);
		FRotator ComponentRotation = MeshComp->GetSocketRotation(InSocketName);

		if (Character->GetWorld()->IsNetMode(NM_DedicatedServer))
		{
			if (AMobyGameCharacter* NewCharacter = Cast<AMobyGameCharacter>(MeshComp->GetOuter()))
			{
				if (AMobyGameAIController* OnwerController = Cast<AMobyGameAIController>(NewCharacter->GetController()))
				{
					if (OnwerController->GetTarget())
					{
						ComponentRotation = FRotationMatrix::MakeFromX(OnwerController->GetTarget()->GetActorLocation() - ComponentLocation).Rotator();
						
						if (NewCharacter->GetCharacterType() >= ECharacterType::FIRST_CLASS_TURRETS &&
							NewCharacter->GetCharacterType() <= ECharacterType::BASE_TOWER)
						{
							if (NewCharacter->GetActorRotation() != FRotator::ZeroRotator)
							{
								ComponentRotation -= NewCharacter->GetActorRotation();
							}
						}
					}
				}
			}

			//Character->GetLocalRole() == ENetRole::ROLE_Authority
			FActorSpawnParameters ActorSpawnParameters;
			ActorSpawnParameters.Instigator = Cast<APawn>(Character);
			if (ABullet* Bullet = Character->GetWorld()->SpawnActor<ABullet>(BulletClass, ComponentLocation, ComponentRotation, ActorSpawnParameters))
			{
				Bullet->SetCheck(bCheck);
				Bullet->SetLifeSpan(LiftTime);
				Bullet->SetBoxSize(BoxSize);
				Bullet->SetRelativePosition(RelativeLocation);
				Bullet->SetSingleTarget(bSingleTarget);
				Bullet->SetBulletType(BulletType);

				if (AMobyGameCharacter* NewCharacter = Cast<AMobyGameCharacter>(MeshComp->GetOuter()))
				{
					if (bBind)
					{
						Bullet->AttachToComponent(NewCharacter->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, InSocketName);
					}

					NewCharacter->AddCurrentBullet(Bullet);

					//?????????
					if (UAnimMontage *InMontage = Cast<UAnimMontage>(Animation))
					{
						if (AMobyGamePlayerState *InPlayerState = NewCharacter->GetPlayerState())
						{
							if (SkillID != INDEX_NONE)
							{
								if (const FSlotAttribute *InSlotAttribute1 = InPlayerState->GetSlotAttributeBySkillID(SkillID))
								{
									Bullet->SetSlotAttribute(InSlotAttribute1);
								}
							}
							else
							{
								if (const FSlotAttribute* InSlotAttribute2 = MethodUnit::GetSlotAttributeByPlayer(InPlayerState, InMontage))
								{
									Bullet->SetSlotAttribute(InSlotAttribute2);
								}
							}
						}
					}
				}
			
				Bullet->UpdateBullet();
			}
		}
	}
}
