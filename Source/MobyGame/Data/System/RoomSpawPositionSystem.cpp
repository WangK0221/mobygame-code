// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "RoomSpawPositionSystem.h"
#include "Engine/TargetPoint.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "Actor/SABPreviewCharacter.h"
#include "MobyGame/Character/CharacterInstance/MobaSABPreviewCharacter.h"

FPlayerPosition::FPlayerPosition()
	:CharacterID(INDEX_NONE)
	, UserID(INDEX_NONE)
	, CurrentCharacter(NULL)
{

}

FRoomSpawPositionSystem::FRoomSpawPositionSystem()
{
	PlayerPositions.AddDefaulted(4);
}

void FRoomSpawPositionSystem::Init(UWorld* InWorld)
{
	//World??ֵ
	World = InWorld;

	if (InWorld)
	{
		TArray<AActor*> TargetPoint;
		for (TActorIterator<ATargetPoint> It(InWorld, ATargetPoint::StaticClass()); It; ++It)
		{
			TargetPoint.Add(*It);
		}

		if (InWorld->GetFirstPlayerController() &&
			InWorld->GetFirstPlayerController()->GetPawn())
		{
			FVector Location = InWorld->GetFirstPlayerController()->GetPawn()->GetActorLocation();
			float TmpDistance = 99999.f;
			AActor* MainTarget = NULL;
			for (auto& Tmp : TargetPoint)
			{
				float Distance = FVector::Distance(Location,Tmp->GetActorLocation());
				if (Distance < TmpDistance)
				{
					TmpDistance = Distance;
					MainTarget = Tmp;
				}
			}

			if (MainTarget)
			{
				MainPosition.SpawnLocation = MainTarget->GetActorLocation();
			
				int32 Index = 0;
				for (int32 i = 0; i < TargetPoint.Num(); i++)
				{
					if (TargetPoint[i] != MainTarget)
					{
						if (PlayerPositions.IsValidIndex(Index))
						{
							PlayerPositions[Index].SpawnLocation = TargetPoint[i]->GetActorLocation();
							Index++;
						}
					}
				}
			}
		}
	}
}

ACharacter* FRoomSpawPositionSystem::SpawnCharacter(
	TSubclassOf<APawn> InClass,
	int32 InCharacterID, 
	int32 InSkinID, 
	int32 InUserID, 
	bool bMain)
{
	if (World)
	{
		auto SpawnMobaActor = [&](FPlayerPosition &InPlayerPosition)->ACharacter*
		{
			//??????Ѿ?ӵ??Ķ??
			if (InPlayerPosition.CurrentCharacter)
			{
				if (!IsValid(InPlayerPosition.CurrentCharacter))
				{
					InPlayerPosition.CurrentCharacter->Destroy();
					InPlayerPosition.CurrentCharacter = NULL;
				}
			}

			ACharacter* InMyPreviewCharacter = NULL;
			if (ACharacter* InCharacter = World->SpawnActor<ACharacter>(
				InClass,
				FVector::ZeroVector,
				FRotator::ZeroRotator))
			{
				if (InCharacter->GetMesh())
				{
					if (AMobaSABPreviewCharacter* InPreviewCharacter = World->SpawnActor<AMobaSABPreviewCharacter>(
						AMobaSABPreviewCharacter::StaticClass(),
						InPlayerPosition.SpawnLocation,
						FRotator::ZeroRotator))
					{
						InPreviewCharacter->UserID = InUserID;
						InPreviewCharacter->CharacterID = InCharacterID;
						InPreviewCharacter->SkinID = InSkinID;

						if (USkeletalMeshComponent* InMesh = InPreviewCharacter->GetMesh())
						{
							InMesh->SetSkeletalMesh(InCharacter->GetMesh()->GetSkeletalMeshAsset());
							InMesh->SetAnimInstanceClass(InCharacter->GetMesh()->GetAnimClass());
						
							InMesh->SetWorldRotation(InMesh->GetComponentRotation() + FRotator(0.f, 90.f, 0.f));
						
							//?????
							if (UCapsuleComponent *InCapsule = InPreviewCharacter->GetCapsuleComponent())
							{
								float CapsuleHalfHeight = InCapsule->GetScaledCapsuleHalfHeight() + 1.f;
							
								FVector ComponentLocation = InMesh->GetRelativeLocation();
								ComponentLocation.Z -= CapsuleHalfHeight;

								InMesh->SetRelativeLocation(ComponentLocation);
							}
						}

						//ע???
						InPreviewCharacter->SetSABObject(World->GetFirstPlayerController());

						//???浱ǰ???
						InPlayerPosition.CurrentCharacter = InPreviewCharacter;

						InMyPreviewCharacter = InPreviewCharacter;
					}
				}

				//??ʹɾ??
				InCharacter->Destroy();
			}

			return InMyPreviewCharacter;
		};

		if (bMain)
		{			//IDע??
			MainPosition.CharacterID = InCharacterID;
			MainPosition.UserID = InUserID;

			return SpawnMobaActor(MainPosition);
		}
		else
		{
			//1.Ѱ? ???λ?
			for (auto &Tmp : PlayerPositions)
			{
				if (Tmp.UserID == InUserID)
				{
					Tmp.CharacterID = InCharacterID;

					return SpawnMobaActor(Tmp);
				}
			}

			//û?????????
			for (auto& Tmp : PlayerPositions)
			{
				if (Tmp.UserID == INDEX_NONE)
				{
					Tmp.UserID = InUserID;
					Tmp.CharacterID = InCharacterID;

					return SpawnMobaActor(Tmp);
				}
			}
		}
	}

	return nullptr;
}
