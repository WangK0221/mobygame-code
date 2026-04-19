// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MobyGame/Core/PlayerControllerBase.h"
#include "MobaGameHallPlayerController.generated.h"

//Camera
//Camera
namespace ECameraArray
{
	enum Type
	{
		TeamCamera = 0,
		RuneCamera,
		ShoppingCamera,
		CameraWeb,
		TutorialCamera,
		CameraQuit,
		CameraComing,
		CamraLeavel,
		GameSettings,
		FriendList,
		Camera_Max
	};
}

//Matinee
namespace EMatineeArray
{
	enum Type
	{
		Matinee_Coming,
		Matinee_Max
	};
}

#define ECC_PreviewMesh ECC_GameTraceChannel1
#define Camera_Border (100)

DECLARE_DELEGATE(FQuickMatchDelegate);
DECLARE_DELEGATE(FZoomInDelegate);
DECLARE_DELEGATE(FZoomOutDelegate);

struct FPreviewParameter
{
	TArray<USkeletalMesh*> SkeletalMeshArray;
	TArray<UClass*> AnimInstance;

	TArray<UAnimMontage*>MontagePreview;
};

class ASceneCapture2D;
class APrimeModules;

UCLASS()
class MOBYGAME_API AMobaGameHallPlayerController : public APlayerControllerBase
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<APrimeModules> PreviewActorClass;
public:

	FQuickMatchDelegate		QuickMatchDelegate;
	FZoomInDelegate			ZoomInDelegate;
	FZoomOutDelegate		ZoomOutDelegate;

	bool bIsUIPreviewActorEnter;
public:
	AMobaGameHallPlayerController();

	virtual void BeginPlay() override;

	virtual void Tick(float DeltaSeconds)override;

	APrimeModules* SpawnPreviewActor(int32 CharacterID = INDEX_NONE, int32 SkinID = INDEX_NONE, bool IsSavePreviewActor = true);

	//??????
private:
	virtual void UpdateStateInputComponents();

	//?ק
	void OnClickedScreenDragAndDropPressed();
	void OnClickedScreenDragAndDropReleased();

	//???
	void OnClickedScreenDragAndMovePressed();
	void OnClickedScreenDragAndMoveReleased();

	//?Ŵ???
	void ZoomIn();
	void ZoomOut();

	//????ת??
	void FMouseXBind(float var);
public:
	bool CheckBorder();

	//?С?????????????
	void MinimizedWindow();
	void MaximizingWindow();

	void UpdateDragAndMovePostionFromSelect();

	void UpdateDragAndDropPostion(float MouseDeltaSeconds, float MultipleNumber = 0);

	//?????????
	void InitCameraAndMatineeArray();

	//???ŵ?ǰ???
	void PlayCurrentCameraAnimation(ECameraArray::Type CameraActor, float BlendTime = 0.4f);

	//???ŵ?ǰmatinee
	void PlayCurrentMatineeAnimation(EMatineeArray::Type NewMatineeActor);

	//?????????
	void GetStrokeTime();

	//???Hall????
	ASceneCapture2D* GetHallSceneCapture2D(FString CameraName = "CameraCapture2D");

	//FORCEINLINE AStoneDefenceGameIIState* GetStoneGameState() { return GetWorld()->GetGameState<AStoneDefenceGameIIState>(); }
	FORCEINLINE ECameraArray::Type GetCurrentCameraState() { return CameraArrayType; }
private:
	APrimeModules* SpawnPreviewActor(const FPreviewParameter& PreviewParameter, bool IsSavePreviewActor = true);

	void AnalysisTableDataToPreview(FPreviewParameter& PreviewParameter, int32 CharacterID = INDEX_NONE, int32 SkinID = INDEX_NONE);
public:

	//?????????Actor
	APrimeModules* PreviewActor;
private:
	ECameraArray::Type CameraArrayType;

	//????????֡????
	FVector2D TmpMosuePostion;

	//׼???ק????Actor
	TWeakObjectPtr<APrimeModules> DragPreviewActor;

	float MouseXAxisValue;

	//??????
	float StrokeCurrentTime;

	FVector StartSwipeCoords;

	TWeakObjectPtr<ASceneCapture2D> SceneCapture2DInstance;

	FVector SceneCapture2DInstancePos;

	//TArray<TWeakObjectPtr<class AMatineeActor>> MatineeArray;//????
	TArray<TWeakObjectPtr<class ACameraActor>>CameraArray;
};
