// Copyright (C) RenZhai.2023.All Rights Reserved.


#include "Bullet.h"
#include "Components/BoxComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "../CharacterInstance/MobyGameCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "../../Common/NumericalCalculationUnit.h"
#include "../AI/AIController/Core/MobyGameAIController.h"
#include "Particles/ParticleSystemComponent.h"
#include "../Damage/BulletDamageType.h"

// Sets default values
ABullet::ABullet()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RootBullet = CreateDefaultSubobject<USceneComponent>(TEXT("BulletRootBullet"));
	BoxDamage = CreateDefaultSubobject<UBoxComponent>(TEXT("BulletNoxDamage"));
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("BulletProjectileMovement"));
	OpenFirePoint = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("OpenFire"));
	Bullet = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("Bullet"));
	
	RootComponent = RootBullet;
	BoxDamage->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	OpenFirePoint->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	Bullet->AttachToComponent(BoxDamage, FAttachmentTransformRules::KeepRelativeTransform);
	
	ProjectileMovement->MaxSpeed = 2000.f;
	ProjectileMovement->InitialSpeed = 1600.f;
	ProjectileMovement->ProjectileGravityScale = 0.f;
	ProjectileMovement->UpdatedComponent = BoxDamage;

	InitialLifeSpan = 4.0f;

	SlotAttribute = NULL;
	bSingleTarget = true;
	bCheck = false;
	Type = EBulletType::BULLET_ATTACK;
	SetReplicates(true);

	//+DefaultChannelResponses=(Channel=ECC_GameTraceChannel2,DefaultResponse=ECR_Overlap,bTraceType=False,bStaticObject=False,Name="Bullet")
	BoxDamage->SetCollisionObjectType(ECC_GameTraceChannel2);
	AttackType = EBulletAttackType::BULLET_NONE;
}

UParticleSystem* ABullet::GetHitParticles()
{
	if (HitParticles.Num())
	{
		int32 Index = FMath::RandRange(0, HitParticles.Num() - 1);
		return HitParticles[Index];
	}

	return NULL;
}

void ABullet::SetBoxSize(const FVector& InSize)
{
	BoxDamage->SetBoxExtent(InSize);
}

void ABullet::SetSingleTarget(bool bInSingleTarget)
{
	bSingleTarget = bInSingleTarget;
}

void ABullet::SetRelativePosition(const FVector& InPosition)
{
	BoxDamage->SetRelativeLocation(InPosition);
}

void ABullet::MultCastEndOpenFireParticle_Implementation()
{
	if (GetLocalRole() != ROLE_Authority)
	{
		SetOpenFireActive(false);
		Bullet->SetActive(false);
	}
}

void ABullet::SetOpenFireActive(bool bActive)
{
	OpenFirePoint->SetActive(bActive);
}

void ABullet::SetSlotAttribute(const FSlotAttribute* InSlotAttribute)
{
	SlotAttribute = InSlotAttribute;
}

void ABullet::SetBulletType(EBulletType InType)
{
	Type = InType;
}

void ABullet::UpdateBullet()
{
	if (AMobyGameCharacter* InstigatorCharacter = Cast<AMobyGameCharacter>(GetInstigator()))
	{
		switch (Type)
		{
		case EBulletType::BULLET_ATTACK:
			break;
		case EBulletType::BULLET_DEFENCE:
			InstigatorCharacter->AddBuff(SlotAttribute, InstigatorCharacter->GetPlayerID());
			break;
		}

		if (SlotAttribute)
		{
			if (AMobyGamePlayerCharacter* NewCharacter = Cast<AMobyGamePlayerCharacter>(InstigatorCharacter))
			{
				if (AMobyGamePlayerState* InPlayerState = MethodUnit::GetPlayerState(GetWorld(), InstigatorCharacter->GetPlayerID()))
				{
					if (!InPlayerState->UseMana(SlotAttribute))
					{
						//?ֹ????
						NewCharacter->bPressSkillKey = false;
					}
				}
			}
		}
	}
}

void ABullet::BeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//???ʩ???
	if (AMobyGameCharacter* InstigatorCharacter = Cast<AMobyGameCharacter>(GetInstigator()))
	{
		if (Type == EBulletType::BULLET_DEFENCE)
		{
			if (ABullet* InTargetBullet = Cast<ABullet>(OtherActor))
			{
				if (InTargetBullet->GetType() != EBulletType::BULLET_DEFENCE)
				{
					//?????ҵ????
					if (AMobyGameCharacter* TargetCharacter = Cast<AMobyGameCharacter>(InTargetBullet->GetInstigator()))
					{
						if (TargetCharacter->GetTeam() != InstigatorCharacter->GetTeam())
						{
							InTargetBullet->Destroy();
						}
					}
				}			
			}
		}
		else
		{
			if (AMobyGameCharacter* TargetCharacter = Cast<AMobyGameCharacter>(OtherActor))
			{
				if (InstigatorCharacter != TargetCharacter)
				{
					bool bTeam = InstigatorCharacter->GetTeam() != TargetCharacter->GetTeam();
					switch (Type)
					{
					case EBulletType::BULLET_GAIN:
						bTeam = InstigatorCharacter->GetTeam() == TargetCharacter->GetTeam();
						break;
					}

					//???
					if (bTeam)
					{
						if (GetWorld()->IsNetMode(NM_DedicatedServer))
						{
							if (!TargetCharacter->IsDie())
							{
								//??
								if (bCheck)
								{
									if (AMobyGameAIController* InstigCharacterController = Cast<AMobyGameAIController>(InstigatorCharacter->GetController()))
									{
										if (InstigCharacterController->GetTarget() != TargetCharacter)
										{
											return;
										}
									}
								}

								float DamageValue = NumericalCalculationUnit::GetDamage(TargetCharacter, InstigatorCharacter, SlotAttribute);

								//???Ż?????
								if (UParticleSystem* InParticle = GetHitParticles())
								{
									if (ProjectileMovement->InitialSpeed == 0)
									{
										TargetCharacter->MultCastHitParticle(TargetCharacter->GetActorLocation(), InParticle);
									}
									else
									{
										TargetCharacter->MultCastHitParticle(BoxDamage->GetComponentLocation(), InParticle);
									}
								}

								//???ݲ??
								if (UClass* InDamageTypeClass = UBulletDamageType::StaticClass())
								{
									if (UBulletDamageType* InDamage = InDamageTypeClass->GetDefaultObject<UBulletDamageType>())
									{
										//ע??
										InDamage->SlotData = SlotAttribute;

										//UBulletDamageType
										UGameplayStatics::ApplyDamage(
											TargetCharacter,
											DamageValue,
											InstigatorCharacter->GetController(),
											InstigatorCharacter,
											InDamageTypeClass);
									}
								}

								if (bSingleTarget)
								{
									Destroy();
								}
							}
						}
					}
				}
			}
		}
	}
}

// Called when the game starts or when spawned
void ABullet::BeginPlay()
{
	Super::BeginPlay();
	
	BoxDamage->OnComponentBeginOverlap.AddUniqueDynamic(this, &ABullet::BeginOverlap);	

	if (AttackType == EBulletAttackType::BULLET_CHAIN)
	{
		ProjectileMovement->StopMovementImmediately();
		BoxDamage->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	AttackTargetSystem.Init(GetWorld(), Cast<AMobyGameCharacter>(GetInstigator()));

	if (GetLocalRole() == ROLE_Authority)
	{
		AttackTargetSystem.RemoveFuntion = [&](AMobyGameCharacter* InCharacter)
		{
			//?㲥
			MultCastRemoveTarget(InCharacter);
		};

		AttackTargetSystem.AddFuntion = [&](AMobyGameCharacter* InCharacter)
		{
			MultCastAddTarget(InCharacter);
		};
	}
}

// Called every frame
void ABullet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (AttackType == EBulletAttackType::BULLET_CHAIN)
	{		
		if (GetLocalRole() == ROLE_Authority)
		{
			AttackTargetSystem.ServerTick(DeltaTime);
		}
		else
		{
			AttackTargetSystem.ClientTick(DeltaTime);
		}		
	}	
}

void ABullet::MultCastRemoveTarget_Implementation(AMobyGameCharacter* InCharacter)
{
	if (GetLocalRole() != ROLE_Authority)
	{
		AttackTargetSystem.ClientRemove(InCharacter);
	}
}

void ABullet::MultCastAddTarget_Implementation(AMobyGameCharacter* InCharacter)
{
	if (GetLocalRole() != ROLE_Authority)
	{
		AttackTargetSystem.ClientAdd(InCharacter);
	}
}

