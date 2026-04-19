// Copyright (C) RenZhai.2023.All Rights Reserved.


#include "MobyGamePlayerCharacter.h"
#include "../../Common/MethodUnit.h"
#include "../../Table/CharacterTable.h"
#include "../../MobyPawn.h"
#include "../../MobyGamePlayerState.h"
#include "../../UI/Game/Character/UI_InformationBar.h"
#include "Components/WidgetComponent.h"
#include "ThreadManage.h"

AMobyGamePlayerCharacter::AMobyGamePlayerCharacter()
	:Super()
{
	bPressSkillKey = false;

	TipComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TipComponent"));
	TipComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	
	TipComponent->SetHiddenInGame(true);
}

void AMobyGamePlayerCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (GetLocalRole() != ENetRole::ROLE_Authority) //?ͻ??˼?????ת
	{
		if (TipComponent)
		{
			if (TipComponent->IsVisible())
			{
				if (GetWorld() && GetWorld()->GetFirstPlayerController())
				{
					FHitResult HitResult;
					GetWorld()->GetFirstPlayerController()->GetHitResultUnderCursor(ECC_Visibility,false, HitResult);
					if (HitResult.bBlockingHit)
					{
						FVector TargetLocation = HitResult.Location;
						TargetLocation.Z = TipComponent->GetComponentLocation().Z;

						FRotator R = FRotationMatrix::MakeFromX(TargetLocation - TipComponent->GetComponentLocation()).Rotator();
						TipComponent->SetWorldRotation(R);
					}
				}
			}
		}
	}
}

void AMobyGamePlayerCharacter::AddExp(float InExp)
{
	if (FCharacterAttribute* InCharacterAttribute = GetCharacterAttribute())
	{
		if (AMobyGameState *InGameState = GetWorld()->GetGameState<AMobyGameState>())
		{
			if (AMobyPawn *InPawn = MethodUnit::GetPawn(GetWorld(),GetPlayerID()))
			{
				InCharacterAttribute->EmpircalValue += InExp;
				if (InCharacterAttribute->EmpircalValue >= InCharacterAttribute->MaxEmpircalValue)
				{
					if (!InCharacterAttribute->IsLvUpperLimit())
					{
						InCharacterAttribute->EmpircalValue -= InCharacterAttribute->MaxEmpircalValue;
						InCharacterAttribute->UpdateLevel();

						InGameState->RequestCharacterAttribute(GetPlayerID(), GetPlayerID(), ECharacterAttributeType::ATTR_NONE);

						//????ӵ?
						if (AMobyGamePlayerState* InPlayerState = GetPlayerState())
						{
							InPlayerState->GetPlayerData()->SkillPoint++;
						}

						//?????
						MultCastWidgetInfo(
							InCharacterAttribute->GetHealthPercentage(),
							InCharacterAttribute->GetManaPercentage());

						//?㲥?ȼ?
						InGameState->NetMulticastCharacterAttribute(this, InCharacterAttribute->Lv, ECharacterAttributeType::ATTR_LV);

						//?ͻ????ʾ?????? ?ʾ????ӵ??
						if (AMobyGamePlayerState* InPlayerState = GetPlayerState())
						{
							InPlayerState->ShowSkillLv();
						}
					}
					else
					{
						//???????
						InCharacterAttribute->EmpircalValue = InCharacterAttribute->MaxEmpircalValue;
					}
				}
				else
				{
					InGameState->RequestCharacterAttribute(GetPlayerID(), GetPlayerID(), ECharacterAttributeType::ATTR_EXP);
				
					//?ͻ????ʾ?????ֵ???
					InPawn->ServerCallClientSpawnDrawText(GetActorLocation(), InExp,0.5f,FLinearColor::Yellow);
				}
			}
		}
	}
}

void AMobyGamePlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (GetLocalRole() != ROLE_Authority)
	{
		CallServerInitWidgetInfo();
	}
}

void AMobyGamePlayerCharacter::CallServerInitWidgetInfo_Implementation()
{
	MethodUnit::ServerCallAllCharacter<AMobyGameCharacter>(GetWorld(), [&](AMobyGameCharacter* InCharacter)->MethodUnit::EServerCallType
	{
		InCharacter->InitWidgetInfo();

		return MethodUnit::EServerCallType::INPROGRESS;
	});
}

UAnimMontage* AMobyGamePlayerCharacter::GetCurrentSkillMontage(int32 InSillID)
{
	int32 CharacterID = MethodUnit::GetCharacterID(GetWorld(), GetPlayerID());
	if (CharacterID != INDEX_NONE)
	{
		if (const FCharacterTable* CharacterTable = MethodUnit::GetCharacterTableByCharacterID(GetWorld(), CharacterID))
		{
			if (CharacterTable->QSkill.ID == InSillID)
			{
				return CharacterTable->QSkill.SkillMontage;
			}
			else if (CharacterTable->WSkill.ID == InSillID)
			{
				return CharacterTable->WSkill.SkillMontage;
			}
			else if (CharacterTable->ESkill.ID == InSillID)
			{
				return CharacterTable->ESkill.SkillMontage;
			}
			else if (CharacterTable->RSkill.ID == InSillID)
			{
				return CharacterTable->RSkill.SkillMontage;
			}
		}
	}

	return NULL;
}

void AMobyGamePlayerCharacter::InitCharacter()
{
	Super::InitCharacter();

	if (AMobyGameState* InState = MethodUnit::GetGameState(GetWorld()))
	{
		if (FCharacterAttribute* Data = InState->GetCharacterAttribute(GetPlayerID()))
		{
			MethodUnit::ServerCallAllPlayer<AMobyPawn>(GetWorld(), [&](AMobyPawn* InPawn)->MethodUnit::EServerCallType
			{
				if (InPawn->GetPlayerID() == GetPlayerID())
				{
					if (AMobyGamePlayerState* InPlayerState = InPawn->GetController()->GetPlayerState<AMobyGamePlayerState>())
					{
						MultCastWidgetInfo_PlayerName(InPlayerState->GetPlayerName());
					}

					return MethodUnit::EServerCallType::PROGRESS_COMPLETE;
				}

				return MethodUnit::EServerCallType::INPROGRESS;
			});

			GThread::Get()->GetCoroutines().BindLambda(1.5f, [&](FCharacterAttribute* InData, AMobyGameState* InGameState)
			{
				InGameState->NetMulticastCharacterAttribute(this, InData->Lv, ECharacterAttributeType::ATTR_LV);
			}, Data, InState);
		}
	}
}

void AMobyGamePlayerCharacter::SkillAttack(int32 InSillID)
{
	int32 CharacterID = MethodUnit::GetCharacterID(GetWorld(), GetPlayerID());
	if (CharacterID != INDEX_NONE)
	{
		if (const FCharacterTable* CharacterTable = MethodUnit::GetCharacterTableByCharacterID(GetWorld(), CharacterID))
		{
			if (UAnimMontage* MontageInstance = GetCurrentSkillMontage(InSillID))
			{
				//???Ŷ???
				MultCastPlayerAnimMontage(MontageInstance);
			}
		}
	}
}

void AMobyGamePlayerCharacter::Die()
{
	DieDelegate.ExecuteIfBound();
}

void AMobyGamePlayerCharacter::SetSkillTip(UMaterialInterface* InMaterialInterface)
{
	if (InMaterialInterface)
	{
		if (TipComponent)
		{
			TipComponent->SetMaterial(0, InMaterialInterface);
			TipComponent->SetHiddenInGame(false);
		}
	}
	else
	{
		if (TipComponent)
		{
			TipComponent->SetHiddenInGame(true);
		}
	}
}

void AMobyGamePlayerCharacter::MultCastWidgetInfo_PlayerName_Implementation(const FString& InPlayerName)
{
	if (GetLocalRole() != ROLE_Authority)
	{
		if (UUI_InformationBar* InformationBar = Cast<UUI_InformationBar>(GetWidget()->GetUserWidgetObject()))
		{
			InformationBar->SetTitle(InPlayerName);
		}
	}
}
