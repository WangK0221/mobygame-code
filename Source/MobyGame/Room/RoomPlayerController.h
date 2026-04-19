// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MobyGame/Core/PlayerControllerBase.h"
#include "Core/SimpleBrowse.h"
#include "Core/SimpleZoom.h"
#include "Interface/SABInterface.h"
#include "RoomPlayerController.generated.h"

class AMobaSABPreviewCharacter;

UCLASS()
class MOBYGAME_API ARoomPlayerController : public APlayerControllerBase,public ISABInterface
{
	GENERATED_BODY()
	
public:
	ARoomPlayerController();

	UFUNCTION(server, reliable)
	void SpawnPreviewActorOnServer(int32 InCharacterID,int32 InSkinID = 0);

	UFUNCTION(client, reliable)
	void SpawnPreviewActorOnClient(int32 InCharacterID,int32 InSkinID = 0, bool bMain=false);

	void UpdateMobyGameCharacter(ACharacter *InNewCharacter);

protected:
	void StopRotateCharacter();
	void Zoom(float InDeltaTime);

	virtual void OnClickedObject();
	virtual void OnResetTargetObject(AActor* InTarget);

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

protected:
	SimpleActorAction::FSimpleBrowse SimpleBrowse;
	SimpleActorAction::FSimpleZoom	 SimpleZoom;

	TArray<TWeakObjectPtr<AMobaSABPreviewCharacter>> MobaCharacters;
};
