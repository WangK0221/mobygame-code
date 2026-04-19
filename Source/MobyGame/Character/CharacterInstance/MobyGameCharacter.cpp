// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobyGameCharacter.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "Components/CapsuleComponent.h"
#include "../../Common/MethodUnit.h"
#include "Components/WidgetComponent.h"
#include "../../UI/Game/Character/UI_InformationBar.h"
#include "Components/ArrowComponent.h"
#include "ThreadManage.h"
#include "../../MobyPawn.h"
#include "Net/UnrealNetwork.h"
#include "../Damage/BulletDamageType.h"
#include "../AI/AIController/Core/MobyGameAIController.h"
#include "MobyGame/Character/Item/Bullet.h"
#include "Kismet/GameplayStatics.h"
#include "MobyGame/MobyGameInstance.h"
#include "MobyGame/MobyGameGameMode.h"

void AMobyGameCharacter::GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION(AMobyGameCharacter, TeamType, COND_SimulatedOnly);
}

AMobyGameCharacter::AMobyGameCharacter()
	:bAttacking(false)
	,AttackCount(0)
	,PlayerID(INDEX_NONE)
{
	bLockRot = true;
	ResetCurrentRot();

	// Set size for player capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
	OpenFriePoint = CreateDefaultSubobject<UArrowComponent>(TEXT("OpenFilePoint"));
	Widget = CreateDefaultSubobject<UWidgetComponent>(TEXT("Widget"));

	Widget->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	OpenFriePoint->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);

	// Don't rotate character to camera direction
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Rotate character to moving direction
	GetCharacterMovement()->RotationRate = FRotator(0.f, 640.f, 0.f);
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;

	// Activate ticking in order to update the cursor every frame.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}

void AMobyGameCharacter::AddBuff(const FSlotAttribute* SlotData, int64 InPlayerID)
{
	//?ʱ??ôд
	if (SlotData)
	{
		//????Ե????Ĺ̶??????
		if (SlotData->Type == ESlotAttributeType::SLOTATTRIBUTETYPE_CONTINUED)
		{
			if (AMobyGamePlayerState* InPlayerState = GetPlayerState())//???
			{
				InPlayerState->AddBuff(SlotData, InPlayerID);
			}
		}
	}
}

void AMobyGameCharacter::ResetCurrentRot()
{
	CurrentRot = GetActorRotation();
}

void AMobyGameCharacter::SetNewHealth(float InHP)
{
	if (UUI_HealthBar* InHealthBar = Cast<UUI_HealthBar>(Widget->GetUserWidgetObject()))
	{
		InHealthBar->SetHealth(InHP);
	}

	if (InHP <= 0.f) //??
	{
		Widget->SetVisibility(false);
	}
}

void AMobyGameCharacter::SetNewMana(float InMP)
{
	if (UUI_InformationBar* InformationBar = Cast<UUI_InformationBar>(Widget->GetUserWidgetObject()))
	{
		InformationBar->SetMana(InMP);
	}
}

void AMobyGameCharacter::SetNewLv(float InLv)
{
	if (UUI_InformationBar* InformationBar = Cast<UUI_InformationBar>(Widget->GetUserWidgetObject()))
	{
		InformationBar->SetLv((int32)InLv);
	}
}

void AMobyGameCharacter::SetVertigo(bool bSet)
{
	//??μ??
	SetSilent(bSet);

	//???ƶ?
	SetLimit(bSet);

	//?????
	LockRot(!bSet);

	//ֹͣ????
	if (AMobyGameAIController *InController = GetController<AMobyGameAIController>())
	{
		InController->SetTargetForce(NULL);
		InController->SetStopAttack(bSet);
	}
}

void AMobyGameCharacter::SetSilent(bool bSet)
{
	if (AMobyGamePlayerState *InGamePlayer = GetPlayerState())
	{
		InGamePlayer->SetLockSkill(bSet);
	}
}

void AMobyGameCharacter::SetLimit(bool bSet)
{
	if (bSet)
	{
		ResetSpeed(0.f);
	}
	else
	{
		ResetSpeed(INDEX_NONE);
	}
}

FVector AMobyGameCharacter::GetHomePoint()
{
	if (AMobyGameAIController* GameAIController = Cast<AMobyGameAIController>(GetController()))
	{
		return GameAIController->HomePoint ;
	}

	return GetActorLocation();
}

AMobyGamePlayerState* AMobyGameCharacter::GetPlayerState()
{
	if (GetLocalRole() == ROLE_Authority)
	{
		return MethodUnit::GetPlayerState(GetWorld(), PlayerID);
	}
	
	return MethodUnit::GetPlayerState(GetWorld());
}

void AMobyGameCharacter::NormalAttack(TWeakObjectPtr<AMobyGameCharacter> InTarget)
{
	if (InTarget.IsValid())
	{
		int32 InCharacterID = MethodUnit::GetCharacterID(GetWorld(), PlayerID);
		if (InCharacterID != INDEX_NONE)
		{
			if (const FCharacterTable* CharacterTable = MethodUnit::GetCharacterTableByCharacterID(GetWorld(), InCharacterID))
			{
				if (AttackCount < CharacterTable->NormalAttack.Num())
				{
					if (UAnimMontage* MontageInstance = CharacterTable->NormalAttack[AttackCount])
					{
						if (AttackCount == CharacterTable->NormalAttack.Num() - 1)
						{
							AttackCount = 0;
						}
						else
						{
							AttackCount++;
						}

						//???Ŷ???
						MultCastPlayerAnimMontage(MontageInstance);
					}
				}
			}
		}
	}
}

void AMobyGameCharacter::MultCastWidgetInfo_Implementation(float InHPPercentage, float InManaPercentage)
{
	if (GetLocalRole() != ROLE_Authority)
	{
		if (UUI_InformationBar* InformationBar = Cast<UUI_InformationBar>(Widget->GetUserWidgetObject()))
		{
			InformationBar->SetHealth(InHPPercentage);
			InformationBar->SetMana(InManaPercentage);
		}
		else if (UUI_HealthBar* InHealthBar = Cast<UUI_HealthBar>(Widget->GetUserWidgetObject()))
		{
			InHealthBar->SetHealth(InHPPercentage);
		}

		if (InHPPercentage <= 0.f) //??
		{
			Widget->SetVisibility(false);
		}
	}
}

bool AMobyGameCharacter::IsDie()
{
	if (FCharacterAttribute *InCharAttro = GetCharacterAttribute())
	{
		if (InCharAttro->Health <= 0.f)
		{
			return true;
		}
	}

	return false;
}

void AMobyGameCharacter::ServerCallClientTakeDamage_Implementation(bool bDie)
{
	Hurt(bDie);
}

void AMobyGameCharacter::SetWidgetVisibility(bool bVisibility)
{
	if (Widget)
	{
		Widget->SetVisibility(bVisibility);
	}
}

void AMobyGameCharacter::UpdateTeamColorAndHealth()
{
	//Ⱦɫ
	if (AMobyGamePlayerState* InPlayerState = MethodUnit::GetPlayerState(GetWorld()))
	{
		if (UUI_HealthBar* InHealthBar = Cast<UUI_HealthBar>(Widget->GetUserWidgetObject()))
		{
			InPlayerState->GetPlayerData()->Team;//????? ???????
			if (InPlayerState->GetPlayerData()->Team == TeamType)
			{
				InHealthBar->SetColor(FLinearColor::Green);
			}
			else if (TeamType == ETeamType::TEAM_NEUTRAL)
			{
				InHealthBar->SetColor(FLinearColor::Yellow);
			}
			else
			{
				InHealthBar->SetColor(FLinearColor::Red);
			}
		}
	}
}

FCharacterAttribute* AMobyGameCharacter::GetCharacterAttribute()
{
	if (AMobyGameState* InState = MethodUnit::GetGameState(GetWorld()))
	{
		return InState->GetCharacterAttribute(PlayerID);
	}

	return NULL;
}

void AMobyGameCharacter::Die()
{

}

void AMobyGameCharacter::Hurt(bool bDie)
{
	if (GetLocalRole() != ROLE_Authority)
	{
		if (!bDie)
		{
			SetWidgetVisibility(true);
		}
		else
		{
			SetWidgetVisibility(false);
		}
	}
}

void AMobyGameCharacter::SetClientWidgetVisibility_Implementation(bool bVisibility)
{
	if (GetLocalRole() != ROLE_Authority)
	{
		SetWidgetVisibility(bVisibility);
	}
}

void AMobyGameCharacter::RegisterCharacter(const int64& InPlayerID,int32 InCharacterID)
{
	PlayerID = InPlayerID;
	if (AMobyGameState *InState = MethodUnit::GetGameState(GetWorld()))
	{
		InState->AddCharacterData(InPlayerID, InCharacterID);
		InState->AddCharacterAILocation(InPlayerID, InCharacterID, GetActorLocation());

		GThread::Get()->GetCoroutines().BindUObject(0.5f, this, &AMobyGameCharacter::InitCharacter);
	}
}

void AMobyGameCharacter::InitWidgetInfo()
{
	//?????
	if (FCharacterAttribute *InCharacterAttribute = GetCharacterAttribute())
	{
		MultCastWidgetInfo(
			InCharacterAttribute->GetHealthPercentage(),
			InCharacterAttribute->GetManaPercentage());
	}
}

void AMobyGameCharacter::AddCurrentBullet(ABullet* InInstance)
{
	if (!BulletWeakPtrs.Contains(InInstance))
	{
		BulletWeakPtrs.Add(InInstance);
	}
}

void AMobyGameCharacter::CallBulletEndOpenFire()
{
	if (BulletWeakPtrs.Num())
	{
		TArray<TWeakObjectPtr<ABullet>> RemoveIndex;

		for (auto &Tmp : BulletWeakPtrs)
		{
			if (Tmp.IsValid())
			{
				Tmp->MultCastEndOpenFireParticle();
			}
			else
			{
				RemoveIndex.Add(Tmp);
			}
		}

		for (auto &Tmp : RemoveIndex)
		{
			BulletWeakPtrs.Remove(Tmp);
		}
	}
}

void AMobyGameCharacter::MultCastPlayerStopAnimMontage_Implementation()
{
	if (GetLocalRole() != ROLE_Authority)
	{
		StopAnimMontage();
	}
}

void AMobyGameCharacter::MultCastRegisterCharacter_Implementation(const int64& InPlayerID)
{
	if (GetLocalRole() != ROLE_Authority)
	{
		PlayerID = InPlayerID;

		if (UUI_HealthBar* InHealthBar = Cast<UUI_HealthBar>(Widget->GetUserWidgetObject()))
		{
			InHealthBar->SetPlayerID(PlayerID);
		}
	}
}

void AMobyGameCharacter::MultCastHitParticle_Implementation(const FVector& InHitLocation, UParticleSystem* InParInstance)
{
	if (GetLocalRole() != ROLE_Authority)
	{
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(),InParInstance, InHitLocation);
	}
}

//????????
void AMobyGameCharacter::InitCharacter()
{
	if (AMobyGameState* InState = MethodUnit::GetGameState(GetWorld()))
	{
		if (FCharacterAttribute* Data = InState->GetCharacterAttribute(PlayerID))
		{
			GetCharacterMovement()->MaxWalkSpeed = Data->WalkSpeed;
			MultCastWidgetInfo(Data->GetHealthPercentage(), Data->GetManaPercentage());

			MultCastRegisterCharacter(PlayerID);
		}
	}

	if (AMobyGameAIController* GameAIController = Cast<AMobyGameAIController>(GetController()))
	{
		GameAIController->HomePoint = GetActorLocation();
	}
}

void AMobyGameCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (GetLocalRole() == ROLE_Authority)
	{
		if (!GetController())
		{
			SpawnDefaultController();
		}	
	}
	else if (GetLocalRole() == ENetRole::ROLE_SimulatedProxy)
	{
		UpdateTeamColorAndHealth();
	}
}

void AMobyGameCharacter::LockRot(bool bInLockRot)
{
	bLockRot = bInLockRot;
}

void AMobyGameCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

	if (GetLocalRole() == ROLE_Authority)
	{
		if (AMobyGameState* InState = MethodUnit::GetGameState(GetWorld()))
		{
			InState->UpdateCharacterAILocation(GetPlayerID(),GetActorLocation());
		}	

		if (!bLockRot)
		{
			SetActorRotation(CurrentRot);
		}
	}
}

float AMobyGameCharacter::TakeDamage(float Damage, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	Super::TakeDamage(Damage, DamageEvent, EventInstigator, DamageCauser);

	if (GetLocalRole() == ROLE_Authority)//if (GetWord()->IsServer())
	{
		if (!IsDie())
		{
			if (AMobyGameCharacter* InDamageCauser = Cast<AMobyGameCharacter>(DamageCauser))
			{
				if (InDamageCauser->GetTeam() != GetTeam())//??鲻һ??ſ?Բ??˺?
				{
					if (AMobyGameState* InState = MethodUnit::GetGameState(GetWorld()))
					{
						if (FCharacterAttribute *InCharacterData = GetCharacterAttribute())//???
						{						
							if (UBulletDamageType* BulletDamageType = DamageEvent.DamageTypeClass->GetDefaultObject<UBulletDamageType>())
							{
								const FSlotAttribute* SlotData = BulletDamageType->SlotData;

								//??
								if (SlotData)
								{
									if (SlotData->Buff)
									{
										AddBuff(SlotData->Buff, InDamageCauser->GetPlayerID());

										//??
										if (SlotData->Buff->EffectType == ESkillEffectType::EFFECT_STRIKE)
										{
											LaunchCharacter(DamageCauser->GetActorForwardVector() * 2000.f, true, true);
										}
										else if (SlotData->Buff->EffectType == ESkillEffectType::EFFECT_LIMIT)
										{
											SetLimit(true);
										}
										else if (SlotData->Buff->EffectType == ESkillEffectType::EFFECT_SILENT)
										{
											SetSilent(true);
										}
										else if (SlotData->Buff->EffectType == ESkillEffectType::EFFECT_VERTIGO)
										{
											SetVertigo(true);
										}
									}
								}

								//????ɫ
								//??????
								InCharacterData->Health -= Damage;
								if (InCharacterData->Health < 0.f)
								{
									InCharacterData->Health = 0.f;
								}

								//?㲥
								ServerCallClientTakeDamage(IsDie());

								//?????
								InState->NetMulticastCharacterAttribute(this, InCharacterData->GetHealthPercentage(), ECharacterAttributeType::ATTR_HEALTH);

								//֪ͨ???I
								InState->RequestCharacterAttribute(PlayerID, PlayerID, ECharacterAttributeType::ATTR_HEALTH);

								{
									//?????????ṹ
									{
										if (InState->IsPlayer(PlayerID))
										{
											if (AMobyPawn* InPawn = MethodUnit::GetPawn(GetWorld(), PlayerID))
											{
												InPawn->ServerCallClientSpawnDrawText(GetActorLocation(), Damage, Damage / InCharacterData->GetMaxHealth(), FLinearColor::Red);
											}
										}
										else
										{
											if (AMobyPawn* InPawn = MethodUnit::GetPawn(GetWorld(), InDamageCauser->GetPlayerID()))
											{
												InPawn->ServerCallClientSpawnDrawText(GetActorLocation(), Damage, Damage / InCharacterData->GetMaxHealth(), FLinearColor::Red);
											}
										}

									}

									if (IsDie())
									{
										//?ִ???
										Die();

										int32 CharacterID = InState->GetCharacterID(PlayerID);
										if (const FCharacterTable* InTable = InState->GetCharacterTableTemplate(CharacterID))
										{
											int32 Index = FMath::RandRange(0, InTable->Death.Num() - 1);
											if (InTable->Death.IsValidIndex(Index))
											{
												MultCastPlayerAnimMontage(InTable->Death[Index]);
											}

											//GThread::Get()->GetCoroutines().BindUObject(10.f, this, &AMobyGameCharacter::MultCastReborn);
										}

										if (InState->IsPlayer(PlayerID))
										{
											InState->Death(PlayerID);

											//֪ͨ?ͻ?????
											if (AMobyGamePlayerState* InPlayerState = GetPlayerState())
											{
												InPlayerState->ServerCallClientDie(InState->GetRebornTime(this));
											}
										}

										//??㽱?
										InState->SettlementDeath(InDamageCauser->GetPlayerID(), PlayerID);
									}
									else
									{
										//????
										if (AMobyGamePlayerState* InPlayerState = GetPlayerState())
										{
											if (InState->IsPlayer(InDamageCauser->GetPlayerID()))
											{
												InPlayerState->AddAssist(InDamageCauser->GetPlayerID());
											}
										}
									}
								}
							}
						}
						//	GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, "GameCharacter");
					}
				}
			}
		}
	}

	return 0;
}

void AMobyGameCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	if (GetLocalRole() != ENetRole::ROLE_Authority)
	{
		if (UUI_HealthBar* InHealthBar = Cast<UUI_HealthBar>(Widget->GetUserWidgetObject()))
		{
			InHealthBar->RemoveDelegate();
		}
	}
}

void AMobyGameCharacter::MultCastPlayerAnimMontage_Implementation(UAnimMontage* InAnimMontage, float InPlayRate /*= 1.0f*/, FName StartSectionName /*= NAME_None*/)
{
	if (InAnimMontage)
	{
		PlayAnimMontage(InAnimMontage, InPlayRate, StartSectionName);
	}
}

FVector AMobyGameCharacter::GoHome()
{
	FVector HomePoint = GetHomePoint();

	//1.?????λ?
	SetActorLocation(HomePoint);

	//2.???ɫ?һ?غϵ???
	if (AMobyGameAIController* GameAIController = Cast<AMobyGameAIController>(GetController()))
	{
		GameAIController->ClearMission();
	}

	//3.??????
	if (AMobyGamePlayerState *InPlayerState = GetPlayerState())
	{
		InPlayerState->GetPawn<AMobyPawn>()->ServerCallClientSetPawnLocation(HomePoint);
	}

	return HomePoint;
}

void AMobyGameCharacter::MultCastReborn_Implementation()
{
	if (GetLocalRole() == ENetRole::ROLE_Authority) //һ??????
	{
		GetCharacterAttribute()->Reset();

		//?????????
		MultCastWidgetInfo(
			GetCharacterAttribute()->GetHealthPercentage(),
			GetCharacterAttribute()->GetManaPercentage());

		if (AMobyGameState* InState = MethodUnit::GetGameState(GetWorld()))
		{
			//֪ͨ???I
			InState->RequestCharacterAttribute(PlayerID, PlayerID, ECharacterAttributeType::ATTR_HEALTH);
		}

		//?ؼ?
		GoHome();
	}
	else
	{
		Widget->SetVisibility(true);

		//֪ͨUI??
		if (AMobyGamePlayerState* InPlayerState = GetPlayerState())
		{
			InPlayerState->Reborn();

			//???????
			//InPlayerState->GetPawn()->SetActorLocation(GetActorLocation());
		}	
	}

	StopAnimMontage();
}

void AMobyGameCharacter::SetTeam(ETeamType InTeamType)
{
	TeamType = InTeamType;
}

void AMobyGameCharacter::SetCharacterType(ECharacterType InCharacterType)
{
	CharacterType = InCharacterType;
}

void AMobyGameCharacter::ResetSpeed(float InSpeed)
{
	if (GetLocalRole() == ENetRole::ROLE_Authority)
	{
		if (FCharacterAttribute* OriginalData = GetCharacterAttribute())
		{
			if (InSpeed == INDEX_NONE)
			{
				GetCharacterMovement()->MaxWalkSpeed = OriginalData->WalkSpeed;
			}
			else
			{
				GetCharacterMovement()->MaxWalkSpeed = InSpeed;
			}
		}
	}
}

FVector AMobyGameCharacter::GetFireLocation()
{
	return OpenFriePoint->GetComponentLocation();
}

FRotator AMobyGameCharacter::GetFireRotator()
{
	return OpenFriePoint->GetComponentRotation();
}
