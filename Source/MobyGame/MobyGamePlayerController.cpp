// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobyGamePlayerController.h"
#include "Runtime/Engine/Classes/Components/DecalComponent.h"
#include "HeadMountedDisplayFunctionLibrary.h"
#include "MobyPawn.h"
#include "Engine/World.h"
#include "Tool/ScreenMoveUnits.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/HUD.h"
#include "SimpleThread.h"
#include "ThreadManage.h"

AMobyGamePlayerController::AMobyGamePlayerController()
{
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Crosshairs;
}

void AMobyGamePlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);

	// keep updating the destination every tick while desired
	if (GetLocalRole() == ENetRole::ROLE_AutonomousProxy)
	{
		if (bMoveToMouseCursor)
		{
			MoveToMouseCursor();
		}

		FScreenMoveUnits().ListenScreenMove(this,10.f);
	}

	//???ick
	GThread::Get()->Tick(DeltaTime);
}

void AMobyGamePlayerController::InitBindDelegate()
{
	TeamInfoDelegate.ExecuteIfBound();
	KillMsgDelegate.ExecuteIfBound();
	GameInfoDelegate.ExecuteIfBound();
	InitSkillInfoDelegate.ExecuteIfBound();
	TopPanelDelegate.ExecuteIfBound();
	CharacterInfoPanelDelegate.ExecuteIfBound();
	SkillInfoDelegate.ExecuteIfBound();
	InventoryDelegate.ExecuteIfBound();
}

void AMobyGamePlayerController::SetupInputComponent()
{
	// set up gameplay key bindings
	Super::SetupInputComponent();

	InputComponent->BindAction("MouseRight", IE_Pressed, this, &AMobyGamePlayerController::OnRightMouseClickPressed);
	InputComponent->BindAction("MouseRight", IE_Released, this, &AMobyGamePlayerController::OnRightMouseClickReleased);

	InputComponent->BindAction("SetDestination", IE_Pressed, this, &AMobyGamePlayerController::OnSetDestinationPressed);
	InputComponent->BindAction("SetDestination", IE_Released, this, &AMobyGamePlayerController::OnSetDestinationReleased);

	// support touch devices 
	InputComponent->BindTouch(EInputEvent::IE_Pressed, this, &AMobyGamePlayerController::MoveToTouchLocation);
	InputComponent->BindTouch(EInputEvent::IE_Repeat, this, &AMobyGamePlayerController::MoveToTouchLocation);
	
	InputComponent->BindAction("ResetVR", IE_Pressed, this, &AMobyGamePlayerController::OnResetVR);
}

void AMobyGamePlayerController::OnResetVR()
{
	UHeadMountedDisplayFunctionLibrary::ResetOrientationAndPosition();
}

void AMobyGamePlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (GetLocalRole() == ENetRole::ROLE_AutonomousProxy)
	{
		SetInputModeGameAndUI();
	}
}

void AMobyGamePlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	GThread::Destroy();
}

void AMobyGamePlayerController::SetInputModeGameAndUI()
{
	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways);
	InputMode.SetHideCursorDuringCapture(false);

	SetInputMode(InputMode);
}

void AMobyGamePlayerController::MoveToMouseCursor()
{
	if (AMobyPawn* MyPawn = Cast<AMobyPawn>(GetPawn()))
	{
		FVector WorldOrigin;
		FVector WorldDirection;
		if(GetClientScreenWorldPostion(WorldOrigin, WorldDirection))
		{
			VerifyMouseWorldPostionClickOnServer(WorldOrigin, WorldDirection);
		}	
	}
}

void AMobyGamePlayerController::MoveToTouchLocation(const ETouchIndex::Type FingerIndex, const FVector Location)
{
	if (AMobyPawn* MyPawn = Cast<AMobyPawn>(GetPawn()))
	{
		FVector2D ScreenSpaceLocation(Location);

		// Trace to see what is under the touch location
		FHitResult HitResult;
		GetHitResultAtScreenPosition(ScreenSpaceLocation, CurrentClickTraceChannel, true, HitResult);
		if (HitResult.bBlockingHit)
		{
			// We hit something, move there
			MyPawn->CharacterMoveToOnServer(HitResult.ImpactPoint);
		}
	}
}

bool AMobyGamePlayerController::GetClientScreenWorldPostion(FVector& InWorldOrigin, FVector& InWorldDirection)
{
	// Trace to see what is under the mouse cursor		
	ULocalPlayer* LocalPlayer = Cast<ULocalPlayer>(Player);
	if (LocalPlayer && LocalPlayer->ViewportClient)
	{
		FVector2D MousePosition;
		if (LocalPlayer->ViewportClient->GetMousePosition(MousePosition))
		{
			// Early out if we clicked on a HUD hitbox
			if (GetHUD() != NULL && GetHUD()->GetHitBoxAtCoordinates(MousePosition, true))
			{
				return false;
			}

			if (UGameplayStatics::DeprojectScreenToWorld(this, MousePosition, InWorldOrigin, InWorldDirection) == true)
			{
				return true;
			}
		}
	}

	return false;
}

void AMobyGamePlayerController::OnSetDestinationPressed()
{
	// set flag to keep updating destination until released
	bMoveToMouseCursor = true;
}

void AMobyGamePlayerController::OnSetDestinationReleased()
{
	// clear flag to indicate we should stop updating the destination
	bMoveToMouseCursor = false;
}

void AMobyGamePlayerController::OnRightMouseClickPressed()
{
	FVector WorldOrigin;
	FVector WorldDirection;
	if (GetClientScreenWorldPostion(WorldOrigin, WorldDirection))
	{
		GetInfoByClickTargetOnServer(WorldOrigin, WorldDirection);
	}
}

void AMobyGamePlayerController::OnRightMouseClickReleased()
{

}

void AMobyGamePlayerController::GetInfoByClickTargetOnServer_Implementation(const FVector& WorldOrigin, const FVector& WorldDirection)
{
	if (AMobyPawn* MyPawn = Cast<AMobyPawn>(GetPawn()))
	{
		FHitResult HitResult;
		FCollisionQueryParams CollisionQueryParams(SCENE_QUERY_STAT(ClickableTrace), false);

		if (AMobyGamePlayerState* InState = GetPlayerState<AMobyGamePlayerState>())
		{
			if (GetWorld()->LineTraceSingleByChannel(HitResult, WorldOrigin, WorldOrigin + WorldDirection * HitResultTraceDistance, ECC_GameTraceChannel1, CollisionQueryParams))
			{
				if (HitResult.bBlockingHit)
				{
					if (AMobyGameCharacter* InTarget = Cast<AMobyGameCharacter>(
#if ENGINE_MAJOR_VERSION == 5
						HitResult.GetActor()))
#elif  ENGINE_MAJOR_VERSION == 4
						HitResult.Actor))
#endif					
					{
						if (MyPawn->GetControllerCharacter() != InTarget)
						{
							InState->UpdateTargetInfo(InTarget->GetPlayerID());
						}
					}
				}
			}
			else if (GetWorld()->LineTraceSingleByChannel(HitResult, WorldOrigin, WorldOrigin + WorldDirection * HitResultTraceDistance, ECC_Visibility, CollisionQueryParams))
			{
				if (HitResult.bBlockingHit)
				{
					InState->ServerCallClientUpdateHideUI();
				}
			}
		}
	}
}

//?????????
void AMobyGamePlayerController::VerifyMouseWorldPostionClickOnServer_Implementation(const FVector& WorldOrigin, const FVector& WorldDirection)
{
	if (AMobyPawn* MyPawn = Cast<AMobyPawn>(GetPawn()))
	{
		FHitResult HitResult;
		FCollisionQueryParams CollisionQueryParams(SCENE_QUERY_STAT(ClickableTrace), false);

		auto TracePos = [&](ECollisionChannel InChannel)->bool
		{
			return GetWorld()->LineTraceSingleByChannel(HitResult, WorldOrigin, WorldOrigin + WorldDirection * HitResultTraceDistance, InChannel, CollisionQueryParams);
		};

		if (TracePos(ECC_GameTraceChannel1))//???????
		{
			if (HitResult.bBlockingHit)//??????ƶ?????
			{
#if ENGINE_MAJOR_VERSION == 5
				if (AMobyGameCharacter* InPlayerCharacter = Cast<AMobyGameCharacter>(HitResult.GetActor()))
#elif ENGINE_MAJOR_VERSION == 4
				if (AMobyGameCharacter* InPlayerCharacter = Cast<AMobyGameCharacter>(HitResult.Actor)
#else
				checkf(0,TEXT("Other UE versions are not supported temporarily."));
				if(0)
#endif
				{
					if (MyPawn->GetControllerCharacter() != InPlayerCharacter)//???????Լ?
					{
						//???????
						MyPawn->CharacterMoveToTargetAttackOnServer(HitResult.ImpactPoint, Cast<APawn>(InPlayerCharacter));
						return;
					}
				}
			}
		}

		if (TracePos(ECC_Visibility))
		{
			if (HitResult.bBlockingHit)//??????ƶ?????
			{
				MyPawn->CharacterMoveToOnServer(HitResult.ImpactPoint);
			}
		}
	}
}

bool AMobyGamePlayerController::VerifyMouseWorldPostionClickOnServer_Validate(const FVector& WorldOrigin, const FVector& WorldDirection)
{
	return true;
}

void AMobyGamePlayerController::CallServerSetSkillRotTarget_Implementation(const FVector& TargetPoint)
{
	if (AMobyPawn *InPawn = GetPawn<AMobyPawn>())
	{
		FRotator R = FRotationMatrix::MakeFromX(TargetPoint - InPawn->GetControllerCharacter()->GetActorLocation()).Rotator();
		InPawn->GetControllerCharacter()->SetActorRotation(R);
	}
}
