// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobaGameHallPlayerController.h"
#include "Engine/TargetPoint.h"
#include "EngineUtils.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "GameFramework/InputSettings.h"
#include "Camera/CameraActor.h"
//#include "Matinee/MatineeActor.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/GameEngine.h"

AMobaGameHallPlayerController::AMobaGameHallPlayerController()
{
	PreviewActor = NULL;
	TmpMosuePostion = FVector2D::ZeroVector;
	DragPreviewActor = NULL;
	MouseXAxisValue = 0;
	StartSwipeCoords = FVector::ZeroVector;
	SceneCapture2DInstance = nullptr;
	bIsUIPreviewActorEnter = false;
	SceneCapture2DInstancePos = FVector::ZeroVector;
//	CheatClass = UGMCommand::StaticClass();
	CameraArrayType = ECameraArray::Type::Camera_Max;
	bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;
	DefaultMouseCursor = EMouseCursor::Crosshairs;
}

void AMobaGameHallPlayerController::BeginPlay()
{
	Super::BeginPlay();

	InitCameraAndMatineeArray();
}

void AMobaGameHallPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	//if (GetWorld()->GetGameInstance<ULoginGameInstance>()->GetGameModeType() == NClientMode::EGameModeType::GAMEMODE_Select)
	//{
	//	UpdateDragAndDropPostion(MouseXAxisValue, 5);

	//	UpdateDragAndMovePostionFromSelect();
	//}
}

APrimeModules* AMobaGameHallPlayerController::SpawnPreviewActor(const FPreviewParameter& PreviewParameter, bool IsSavePreviewActor)
{
	if (PreviewActorClass)
	{
		if (PreviewActor)
		{
			PreviewActor->Destroy();
			PreviewActor = NULL;
		}

		FVector SpawnLoaction = FVector::ZeroVector;
		FRotator SpawnRotator = FRotator::ZeroRotator;

		for (TActorIterator<ATargetPoint> It(GetWorld(), ATargetPoint::StaticClass()); It; ++It)
		{
			ATargetPoint* Actor = *It;
			if (!IsValid(Actor))
			{
				SpawnLoaction = Actor->GetActorLocation();
				SpawnRotator = Actor->GetActorRotation();
				break;
			}
		}

		PreviewActor = GetWorld()->SpawnActor<APrimeModules>(PreviewActorClass, SpawnLoaction, SpawnRotator);

		if (PreviewActor)
		{
			PreviewActor->InitCharacter(PreviewParameter.SkeletalMeshArray, PreviewParameter.AnimInstance, PreviewParameter.MontagePreview);

			if (IsSavePreviewActor)
			{
				DragPreviewActor = PreviewActor;
			}
		}
	}

	return PreviewActor;
}

APrimeModules* AMobaGameHallPlayerController::SpawnPreviewActor(int32 CharacterID /*= INDEX_NONE*/, int32 SkinID /*= INDEX_NONE*/, bool IsSavePreviewActor /*= true*/)
{
	FPreviewParameter PreviewParameter;
	AnalysisTableDataToPreview(PreviewParameter, CharacterID, SkinID);

	return SpawnPreviewActor(PreviewParameter, IsSavePreviewActor);
}

void AMobaGameHallPlayerController::UpdateStateInputComponents()
{
	//if (GetWorld() && GetWorld()->GetGameInstance<ULoginGameInstance>())
	//{
	//	if (GetWorld()->GetGameInstance<ULoginGameInstance>()->GetGameModeType() == NClientMode::EGameModeType::GAMEMODE_Select ||
	//		GetWorld()->GetGameInstance<ULoginGameInstance>()->GetGameModeType() == NClientMode::EGameModeType::GAMEMODE_Hall)
	//	{
			InputComponent->BindAction("ClickedScreenDragAndDrop", IE_Pressed, this, &AMobaGameHallPlayerController::OnClickedScreenDragAndDropPressed);
			InputComponent->BindAction("ClickedScreenDragAndDrop", IE_Released, this, &AMobaGameHallPlayerController::OnClickedScreenDragAndDropReleased);

			InputComponent->BindAction("ClickedScreenDragAndMove", IE_Pressed, this, &AMobaGameHallPlayerController::OnClickedScreenDragAndMovePressed);
			InputComponent->BindAction("ClickedScreenDragAndMove", IE_Released, this, &AMobaGameHallPlayerController::OnClickedScreenDragAndMoveReleased);

			InputComponent->BindAction("TWheelUp", IE_Pressed, this, &AMobaGameHallPlayerController::ZoomIn);
			InputComponent->BindAction("TWheelDown", IE_Pressed, this, &AMobaGameHallPlayerController::ZoomOut);

			InputComponent->BindAxis("PlayerMouseX", this, &AMobaGameHallPlayerController::FMouseXBind);
	//	}
	//}
}

void AMobaGameHallPlayerController::OnClickedScreenDragAndDropPressed()
{
	//if (GetWorld()->GetGameInstance<ULoginGameInstance>()->GetGameModeType() == NClientMode::EGameModeType::GAMEMODE_Select)
	//{
	//	if (DragPreviewActor.Get())
	//	{
	//		DragPreviewActor = nullptr;
	//		TmpMosuePostion = FVector2D::ZeroVector;
	//	}

	//	FHitResult Hit;
	//	GetHitResultUnderCursor(ECC_PreviewMesh, false, Hit);

	//	if (Hit.Actor == PreviewActor && PreviewActor != nullptr)
	//	{
	//		DragPreviewActor = PreviewActor;
	//	}
	//	else
	//	{
	//		DragPreviewActor = nullptr;
	//	}
	//}
	//else if (GetWorld()->GetGameInstance<ULoginGameInstance>()->GetGameModeType() == NClientMode::EGameModeType::GAMEMODE_Hall)
	{
		TmpMosuePostion = FVector2D::ZeroVector;
	}
}

void AMobaGameHallPlayerController::OnClickedScreenDragAndDropReleased()
{
	TmpMosuePostion = FVector2D::ZeroVector;

//	if (GetWorld()->GetGameInstance<ULoginGameInstance>()->GetGameModeType() == NClientMode::EGameModeType::GAMEMODE_Select)
	{
		if (DragPreviewActor.Get())
		{
			DragPreviewActor = nullptr;
		}
	}
	//else if (GetWorld()->GetGameInstance<ULoginGameInstance>()->GetGameModeType() == NClientMode::EGameModeType::GAMEMODE_Hall)
	{

	}
}

void AMobaGameHallPlayerController::UpdateDragAndDropPostion(float MouseDeltaSeconds, float MultipleNumber)
{
	if (DragPreviewActor.Get())
	{
		float PreviewMeshRotatorSpeed = MouseDeltaSeconds * MultipleNumber;

		float CurrentYaw = DragPreviewActor->GetActorRotation().Yaw;
		CurrentYaw += (-1) * PreviewMeshRotatorSpeed;

		FRotator TargetRotator = DragPreviewActor->GetActorRotation();
		TargetRotator.Yaw = CurrentYaw;

		DragPreviewActor->SetActorRotation(TargetRotator);
	}
}

void AMobaGameHallPlayerController::InitCameraAndMatineeArray()
{
	//if (GetWorld()->GetGameInstance<ULoginGameInstance>() &&
	//	GetWorld()->GetGameInstance<ULoginGameInstance>()->GetGameModeType() == NClientMode::EGameModeType::GAMEMODE_Hall)
	//{
		//if (CameraArray.Num() == 0)
		//{
		//	//////////////////////////////////////////////////////////////////////////
		//	TArray<AActor*> CurrentLevelActor;
		//	//??????????CameraActor
		//	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ACameraActor::StaticClass(), CurrentLevelActor);
		//	CameraArray.SetNum(CurrentLevelActor.Num());
		//	//????????
		//	for (AActor* ElemCamera : CurrentLevelActor)
		//	{
		//		ACameraActor* CurrentCamera = Cast<ACameraActor>(ElemCamera);
		//		if (CurrentCamera)
		//		{

		//			//?Ϸ??ʼ???
		//			if (CurrentCamera->GetName() == "TeamCamera")
		//			{
		//				CameraArray[ECameraArray::TeamCamera] = CurrentCamera;
		//				continue;
		//			}

		//			//?Ϸ?洢???
		//			if (CurrentCamera->GetName() == "RuneCamera")
		//			{
		//				CameraArray[ECameraArray::RuneCamera] = CurrentCamera;
		//				continue;
		//			}

		//			//?Ϸ?????
		//			if (CurrentCamera->GetName() == "ShoppingCamera")
		//			{
		//				CameraArray[ECameraArray::ShoppingCamera] = CurrentCamera;
		//				continue;
		//			}

		//			//?Ϸ?̳??????
		//			if (CurrentCamera->GetName() == "TutorialCamera")
		//			{
		//				CameraArray[ECameraArray::TutorialCamera] = CurrentCamera;
		//				continue;
		//			}

		//			//?Ϸ???վ???
		//			if (CurrentCamera->GetName() == "CameraWeb")
		//			{
		//				CameraArray[ECameraArray::CameraWeb] = CurrentCamera;
		//				continue;
		//			}

		//			//?Ϸ??????
		//			if (CurrentCamera->GetName() == "CameraQuit")
		//			{
		//				CameraArray[ECameraArray::CameraQuit] = CurrentCamera;
		//				continue;
		//			}

		//			//?Ϸ???????
		//			if (CurrentCamera->GetName() == "CameraComing")
		//			{
		//				CameraArray[ECameraArray::CameraComing] = CurrentCamera;
		//				continue;
		//			}

		//			//?Ϸ?????????
		//			if (CurrentCamera->GetName() == "CamraLeavel")
		//			{
		//				CameraArray[ECameraArray::CamraLeavel] = CurrentCamera;
		//				continue;
		//			}

		//			if (CurrentCamera->GetName() == "GameSettings")
		//			{
		//				CameraArray[ECameraArray::GameSettings] = CurrentCamera;
		//				continue;
		//			}

		//			if (CurrentCamera->GetName() == "FriendList")
		//			{
		//				CameraArray[ECameraArray::FriendList] = CurrentCamera;
		//				continue;
		//			}
		//		}
		//	}

		//	//////////////////////////////////////////////////////////////////////////
		//	//??????????atinee
		//	CurrentLevelActor.Empty();
		//	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AMatineeActor::StaticClass(), CurrentLevelActor);
		//	MatineeArray.SetNum(CurrentLevelActor.Num());
		//	//?????Matinee
		//	for (AActor* ElemMatinee : CurrentLevelActor)
		//	{
		//		AMatineeActor* CurrentMatinee = Cast<AMatineeActor>(ElemMatinee);
		//		if (CurrentMatinee)
		//		{
		//			//???Ž??
		//			if (CurrentMatinee->GetName() == "MatineeComing")
		//			{
		//				MatineeArray[EMatineeArray::Matinee_Coming] = CurrentMatinee;
		//				continue;
		//			}
		//		}
		//	}
		//}
	//}
}

void AMobaGameHallPlayerController::PlayCurrentCameraAnimation(ECameraArray::Type CameraActor, float BlendTime)
{
	//if (GetWorld()->GetGameInstance<ULoginGameInstance>() &&
	//	GetWorld()->GetGameInstance<ULoginGameInstance>()->GetGameModeType() == NClientMode::EGameModeType::GAMEMODE_Hall)
	//{
		//??ǰ?
		if (GetWorld()->GetFirstPlayerController())
		{
			bool IsPlaySuccess = false;

			//???????
			if (CameraArray.IsValidIndex(CameraActor))
			{
				//????????ӽ?
				if (CameraArray[CameraActor].Get())
				{
					GetWorld()->GetFirstPlayerController()->SetViewTargetWithBlend(CameraArray[CameraActor].Get(), BlendTime);
					CameraArrayType = CameraActor;
					IsPlaySuccess = true;
				}
			}

			if (IsPlaySuccess)
			{
				//??ʼ???
				GetStrokeTime();
			}
		}
	//}
}

void AMobaGameHallPlayerController::PlayCurrentMatineeAnimation(EMatineeArray::Type NewMatineeActor)
{
	//if (GetWorld()->GetGameInstance<ULoginGameInstance>() &&
	//	GetWorld()->GetGameInstance<ULoginGameInstance>()->GetGameModeType() == NClientMode::EGameModeType::GAMEMODE_Hall)
	//{
		//????atinee
		//if (NewMatineeActor != EMatineeArray::Matinee_Max)
		//{
		//	if (MatineeArray.IsValidIndex(NewMatineeActor))
		//	{
		//		if (MatineeArray[NewMatineeActor].Get())
		//		{
		//			MatineeArray[NewMatineeActor].Get()->Play();
		//		}
		//	}
		//}
	//}
}

void AMobaGameHallPlayerController::GetStrokeTime()
{
	StrokeCurrentTime = 1.0f;
}

void AMobaGameHallPlayerController::OnClickedScreenDragAndMovePressed()
{
//	if (GetWorld()->GetGameInstance<ULoginGameInstance>()->GetGameModeType() == NClientMode::EGameModeType::GAMEMODE_Select)
	/*{
		StartSwipeCoords = FVector::ZeroVector;

		FVector2D MousePosFormScreen = FVector2D::ZeroVector;
		GetMousePosition(MousePosFormScreen.X, MousePosFormScreen.Y);

		FHitResult Hit;
		FVector WorldPosByScrrenPos = FVector::ZeroVector;

		if (GetHitResultAtScreenPosition(MousePosFormScreen, ECC_PreviewMesh, true, Hit))
		{
			StartSwipeCoords = Hit.ImpactPoint;
		}
	}*/
}

void AMobaGameHallPlayerController::UpdateDragAndMovePostionFromSelect()
{
	if (StartSwipeCoords != FVector::ZeroVector)
	{
		FVector2D MousePosFormScreen = FVector2D::ZeroVector;
		GetMousePosition(MousePosFormScreen.X, MousePosFormScreen.Y);

		FHitResult Hit;
		if (GetHitResultAtScreenPosition(MousePosFormScreen, ECC_PreviewMesh, true, Hit))
		{
			FVector Delta = StartSwipeCoords - Hit.ImpactPoint;

			Delta.X = 0;
			if (Delta.IsNearlyZero() == false)
			{
				FVector WorldPosByScrrenPos = StartSwipeCoords + Hit.ImpactPoint;
				FVector CurrentCamera = GetPawn()->GetActorLocation();
				CurrentCamera += Delta;

				//if (CheckBorder())
				//{
				GetPawn()->SetActorRelativeLocation(CurrentCamera);
				//}	
			}
		}
	}
}

void AMobaGameHallPlayerController::OnClickedScreenDragAndMoveReleased()
{
	StartSwipeCoords = FVector::ZeroVector;
}

void AMobaGameHallPlayerController::FMouseXBind(float var)
{
//	if (GetWorld()->GetGameInstance<ULoginGameInstance>()->GetGameModeType() == NClientMode::EGameModeType::GAMEMODE_Select)
	{
		MouseXAxisValue = var;
	}
}

bool AMobaGameHallPlayerController::CheckBorder()
{
	FVector CurrentLocation = FVector::ZeroVector;

	if (GetPawn()->GetActorLocation().Z >= 0)
	{
		if (GetPawn()->GetActorLocation().Z <= Camera_Border)
		{
			if (GetPawn()->GetActorLocation().Y >= -Camera_Border)
			{
				if (GetPawn()->GetActorLocation().Y <= Camera_Border)
				{
					return true;
				}
				else
				{
					CurrentLocation = GetPawn()->GetActorLocation();
					CurrentLocation.Y = Camera_Border;

					GetPawn()->SetActorLocation(CurrentLocation);
				}
			}
			else
			{
				CurrentLocation = GetPawn()->GetActorLocation();
				CurrentLocation.Y = -Camera_Border;

				GetPawn()->SetActorLocation(CurrentLocation);
			}
		}
		else
		{
			CurrentLocation = GetPawn()->GetActorLocation();
			CurrentLocation.Z = Camera_Border;

			GetPawn()->SetActorLocation(CurrentLocation);
		}
	}
	else
	{
		CurrentLocation = GetPawn()->GetActorLocation();
		CurrentLocation.Z = 0.f;

		GetPawn()->SetActorLocation(CurrentLocation);
	}

	return false;
}

void AMobaGameHallPlayerController::MinimizedWindow()
{
	//?Runtimeģʽ?
	UGameEngine* gameEngine = Cast<UGameEngine>(GEngine);
	if (gameEngine)
	{
		TSharedPtr<SWindow> windowPtr = gameEngine->GameViewportWindow.Pin();
		SWindow* window = windowPtr.Get();

		if (window)
		{
			window->Minimize();
		}
	}
}

void AMobaGameHallPlayerController::MaximizingWindow()
{
	//?Runtimeģʽ?
	UGameEngine* gameEngine = Cast<UGameEngine>(GEngine);
	if (gameEngine)
	{
		TSharedPtr<SWindow> windowPtr = gameEngine->GameViewportWindow.Pin();
		SWindow* window = windowPtr.Get();

		if (window)
		{
			window->Maximize();
		}
	}
}

void AMobaGameHallPlayerController::AnalysisTableDataToPreview(FPreviewParameter& PreviewParameter, int32 CharacterID, int32 SkinID)
{
	////???D
	//class FCheckID
	//{
	//public:

	//	//????
	//	enum class EPreviewType :uint8
	//	{
	//		NONE = 0,
	//		SKIN = 2,
	//		CHARACTER = 4,
	//		MAX
	//	};

	//	FCheckID(int32 CharacterID, int32 SkinID)
	//	{
	//		this->CharacterID = CharacterID;
	//		this->SkinID = SkinID;
	//	}

	//	//?????
	//	FORCEINLINE EPreviewType IsSkinID()
	//	{
	//		if (CharacterID != INDEX_NONE && SkinID == INDEX_NONE)
	//		{
	//			return EPreviewType::CHARACTER;
	//		}
	//		else if (CharacterID != INDEX_NONE && SkinID != INDEX_NONE)
	//		{
	//			return EPreviewType::SKIN;
	//		}

	//		return EPreviewType::NONE;
	//	}
	//private:

	//	int32 CharacterID;
	//	int32 SkinID;
	//};

	//FCheckID* CheckID = new FCheckID(CharacterID, SkinID);

	//FCharacterSkinInfoData* CharacterSkinInfo = MLocalDataManage::Get()->FindTableData<FCharacterSkinInfoData>(ETableDataType::CHARACTER_SKIN, SkinID);
	//FCharacterInfoData* CharacterInfo = MLocalDataManage::Get()->FindTableData<FCharacterInfoData>(ETableDataType::CHARACTER_INFO, CharacterID);

	//if (CharacterInfo)
	//{
	//	//????????
	//	{
	//		TArray<FString> SkeMeshStr;

	//		switch (CheckID->IsSkinID())
	//		{
	//		case FCheckID::EPreviewType::CHARACTER:
	//		{
	//			if (!CharacterInfo->DefaultSkinPath.IsEmpty())
	//			{
	//				CharacterInfo->DefaultSkinPath.ParseIntoArray(SkeMeshStr, TEXT(","));
	//			}
	//			break;
	//		}
	//		case FCheckID::EPreviewType::SKIN:
	//		{
	//			if (CharacterSkinInfo)
	//			{
	//				if (!CharacterSkinInfo->SkePath.IsEmpty())
	//				{
	//					CharacterSkinInfo->SkePath.ParseIntoArray(SkeMeshStr, TEXT(","));
	//				}
	//			}
	//			break;
	//		}
	//		}

	//		for (FString PathStr : SkeMeshStr)
	//		{
	//			USkeletalMesh* USkele = MStaticLoadingManage::Get()->Load<USkeletalMesh>(PathStr);
	//			if (USkele)
	//			{
	//				PreviewParameter.SkeletalMeshArray.Add(USkele);
	//			}
	//		}
	//	}

	//	//??ض???ʵ?
	//	{
	//		TArray<FString> AnimInstanceStr;

	//		if (!CharacterInfo->AnimInstancePath.IsEmpty())
	//		{
	//			CharacterInfo->AnimInstancePath.ParseIntoArray(AnimInstanceStr, TEXT(","));
	//		}

	//		for (FString AnimInstanceS : AnimInstanceStr)
	//		{
	//			//??Ӷ???ʵ?
	//			UBlueprintCore* AnimBlueprintInstance = MStaticLoadingManage::Get()->Load<UBlueprintCore>(AnimInstanceS);
	//			if (AnimBlueprintInstance)
	//			{
	//				if (AnimBlueprintInstance->GeneratedClass)
	//				{
	//					PreviewParameter.AnimInstance.Add(AnimBlueprintInstance->GeneratedClass);
	//				}
	//			}

	//		}
	//	}

	//	//??????????
	//	{
	//		TArray<FString> AnimMontageArray;

	//		if (!CharacterInfo->CtrlAimPath.IsEmpty())
	//		{
	//			CharacterInfo->CtrlAimPath.ParseIntoArray(AnimMontageArray, TEXT(","));
	//		}

	//		for (FString AnimStr : AnimMontageArray)
	//		{
	//			//?̫?
	//			UAnimMontage* AnimMontage = MStaticLoadingManage::Get()->Load<UAnimMontage>(AnimStr);
	//			if (AnimMontage)
	//			{
	//				PreviewParameter.MontagePreview.Add(AnimMontage);
	//			}
	//		}
	//	}
	//}

	////??ż?ID
	//delete CheckID;
	//CheckID = nullptr;
}

void AMobaGameHallPlayerController::ZoomIn()
{
	if (GetWorld())
	{
	/*	if (GetWorld()->GetGameInstance<ULoginGameInstance>()->GetGameModeType() == NClientMode::EGameModeType::GAMEMODE_Select)
		{
			ZoomInDelegate.ExecuteIfBound();
		}
		else if (GetWorld()->GetGameInstance<ULoginGameInstance>()->GetGameModeType() == NClientMode::EGameModeType::GAMEMODE_Hall && bIsUIPreviewActorEnter)
		{
			if (GetHallSceneCapture2D())
			{
				if (GetHallSceneCapture2D()->GetActorLocation().X < SceneCapture2DInstancePos.X + 120)
				{
					FVector CurrentCamera = GetHallSceneCapture2D()->GetActorLocation();
					CurrentCamera += FVector(20.f, 0.f, 0.f);

					GetHallSceneCapture2D()->SetActorLocation(CurrentCamera);
				}
			}
		}*/
	}
}

void AMobaGameHallPlayerController::ZoomOut()
{
	if (GetWorld())
	{
		/*if (GetWorld()->GetGameInstance<ULoginGameInstance>()->GetGameModeType() == NClientMode::EGameModeType::GAMEMODE_Select)
		{
			ZoomOutDelegate.ExecuteIfBound();
		}
		else if (GetWorld()->GetGameInstance<ULoginGameInstance>()->GetGameModeType() == NClientMode::EGameModeType::GAMEMODE_Hall && bIsUIPreviewActorEnter)
		{
			if (GetHallSceneCapture2D())
			{
				if (GetHallSceneCapture2D()->GetActorLocation().X > SceneCapture2DInstancePos.X)
				{
					FVector CurrentCamera = GetHallSceneCapture2D()->GetActorLocation();
					CurrentCamera += FVector(-20.f, 0.f, 0.f);

					GetHallSceneCapture2D()->SetActorLocation(CurrentCamera);
				}
			}
		}*/
	}
}

ASceneCapture2D* AMobaGameHallPlayerController::GetHallSceneCapture2D(FString CameraName)
{
	if (!SceneCapture2DInstance.IsValid())
	{
		for (TActorIterator<ASceneCapture2D> It(GetWorld(), ASceneCapture2D::StaticClass()); It; ++It)
		{
			ASceneCapture2D* Actor = *It;
			if (!IsValid(Actor))
			{
				if (Actor->GetName() == CameraName)
				{
					SceneCapture2DInstance = Actor;
					SceneCapture2DInstancePos = Actor->GetActorLocation();

					break;
				}
			}
		}
	}

	return SceneCapture2DInstance.Get();
}

