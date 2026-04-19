// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "RoomPlayerController.h"
#include "RoomGameState.h"
#include "../Table/CharacterTable.h"
#include "../MobyGameInstance.h"
#include "../Common/MethodUnit.h"
#include "RoomPawn.h"
#include "MobyGame/Character/CharacterInstance/MobaSABPreviewCharacter.h"

ARoomPlayerController::ARoomPlayerController()
{
	bShowMouseCursor = true;

	bEnableClickEvents = true;
	bEnableTouchEvents = true;
}

void ARoomPlayerController::BeginPlay()
{
	Super::BeginPlay();

	//ע????????
	if (!GetWorld()->IsNetMode(NM_DedicatedServer))
	{
		SimpleBrowse.Register(this, NULL);
		SimpleZoom.Register(GetPawn(), 400.f);
	}
}

void ARoomPlayerController::SpawnPreviewActorOnServer_Implementation(int32 InCharacterID, int32 InSkinID)
{
	SpawnPreviewActorOnClient(InCharacterID, InSkinID,true);

	if (ARoomPawn* InMyPawn = GetPawn<ARoomPawn>())
	{
		if (UMobyGameInstance* InGameInstance = GetWorld()->GetGameInstance<UMobyGameInstance>())
		{
			if (FMobaTeamInfo* InMyTemInfo = InGameInstance->FindMobaTeamInfo(InMyPawn->GetUserID()))
			{
				InMyTemInfo->CharacterID = InCharacterID;
				InMyTemInfo->SkinID = InSkinID;

				ETeamType MyTeam = InMyTemInfo->Team;

				//??????
				MethodUnit::ServerCallAllPlayerController<ARoomPlayerController>(
				GetWorld(),
				[&](ARoomPlayerController* InPlayerController)->MethodUnit::EServerCallType
				{
					if (InPlayerController)
					{
						if (ARoomPawn* InPawn = InPlayerController->GetPawn<ARoomPawn>())
						{
							if (InPawn->GetUserID() != InMyPawn->GetUserID())//?????????
							{
								if (FMobaTeamInfo* TemInfo = InGameInstance->FindMobaTeamInfo(InPawn->GetUserID()))
								{
									if (TemInfo->Team == MyTeam)
									{
										InPlayerController->SpawnPreviewActorOnClient(InCharacterID, InSkinID, false);
									}
								}
							}
						}
					}

					return MethodUnit::EServerCallType::INPROGRESS;
				});
			}
		}
	}
}

void ARoomPlayerController::SpawnPreviewActorOnClient_Implementation(
	int32 InCharacterID,
	int32 InSkinID,
	bool bMain)
{
	if (UMobyGameInstance *InGameInstance = GetWorld()->GetGameInstance<UMobyGameInstance>())
	{
		if (ARoomGameState* InGameState = GetWorld()->GetGameState<ARoomGameState>())
		{
			if (const FCharacterTable* InCharacterTable = InGameState->GetCharacterTableTemplate(InCharacterID))
			{
				if (ACharacter* InCharacter = InGameState->SpawnCharacter(
					InCharacterTable->CharacterClass,
					InCharacterID,
					InSkinID,
					InGameInstance->GetUserInfo().UserID,
					bMain))
				{
					//?????µĽ??
					UpdateMobyGameCharacter(InCharacter);
				}
			}
		}
	}
}

void ARoomPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindAction("MouseClick", IE_Released, this, &ARoomPlayerController::StopRotateCharacter);

	InputComponent->BindAxis("Zoom", this, &ARoomPlayerController::Zoom);
}

void ARoomPlayerController::Zoom(float InDeltaTime)
{
	if (InDeltaTime > 0)
	{
		SimpleZoom.ZoomPositive(InDeltaTime * 10.f);
	}
	else if (InDeltaTime < 0)
	{
		SimpleZoom.ZoomNegative(InDeltaTime * 10.f);
	}
}

void ARoomPlayerController::StopRotateCharacter()
{
	SimpleBrowse.EndBrowsing();
}

void ARoomPlayerController::OnClickedObject()
{
	SimpleBrowse.OpenBrowsing();
}

void ARoomPlayerController::OnResetTargetObject(AActor* InTarget)
{
	SimpleBrowse.ResetTarget(InTarget);
}

void ARoomPlayerController::UpdateMobyGameCharacter(ACharacter* InNewCharacter)
{
	if (AMobaSABPreviewCharacter *InPreviewCharacter = Cast<AMobaSABPreviewCharacter>(InNewCharacter))
	{
		AMobaSABPreviewCharacter* InRemovePreviewCharacter = NULL;

		//???????????ͬ??serID
		for (auto& Tmp : MobaCharacters)
		{
			if (InPreviewCharacter->UserID == Tmp->UserID)
			{
				InRemovePreviewCharacter = Tmp.Get();
				InRemovePreviewCharacter->Destroy();
				break;
			}
		}

		if (InRemovePreviewCharacter)
		{
			MobaCharacters.Remove(InRemovePreviewCharacter);
		}

		MobaCharacters.Add(InPreviewCharacter);
	}
}
