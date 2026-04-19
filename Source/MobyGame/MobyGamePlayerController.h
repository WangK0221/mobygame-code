// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MobyGame/Core/PlayerControllerBase.h"
#include "MobyGamePlayerController.generated.h"

UCLASS()
class AMobyGamePlayerController : public APlayerControllerBase
{
	GENERATED_BODY()

public:
	FSimpleDelegate TeamInfoDelegate;
	FSimpleDelegate KillMsgDelegate;
	FSimpleDelegate GameInfoDelegate;
	FSimpleDelegate SkillInfoDelegate;
	FSimpleDelegate InitSkillInfoDelegate;
	FSimpleDelegate TopPanelDelegate;
	FSimpleDelegate CharacterInfoPanelDelegate;
	FSimpleDelegate InventoryDelegate;

public:
	AMobyGamePlayerController();

public:
	void InitBindDelegate();

protected:
	/** True if the controlled character should navigate to the mouse cursor. */
	uint32 bMoveToMouseCursor : 1;
	
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

	// Begin PlayerController interface
	virtual void PlayerTick(float DeltaTime) override;
	virtual void SetupInputComponent() override;

	virtual void BeginPlay() override;

	// End PlayerController interface

	/** Resets HMD orientation in VR. */
	void OnResetVR();

	/** Navigate player to the current mouse cursor location. */
	void MoveToMouseCursor();

	/** Navigate player to the current touch location. */
	void MoveToTouchLocation(const ETouchIndex::Type FingerIndex, const FVector Location);

	bool GetClientScreenWorldPostion(FVector &InWorldOrigin, FVector &InWorldDirection);

	void SetInputModeGameAndUI();

protected:
	/** Input handlers for SetDestination action. */
	void OnSetDestinationPressed();
	void OnSetDestinationReleased();

	/** Input handlers for SetDestination action. */
	void OnRightMouseClickPressed();
	void OnRightMouseClickReleased();

public:
	UFUNCTION(server, reliable)
	void CallServerSetSkillRotTarget(const FVector& TargetPoint);

protected:
	UFUNCTION(server, reliable, WithValidation)
	void VerifyMouseWorldPostionClickOnServer(const FVector& WorldOrigin,const FVector &WorldDirection);

	UFUNCTION(server, reliable)
	void GetInfoByClickTargetOnServer(const FVector& WorldOrigin, const FVector& WorldDirection);
};


