// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_ActorBrowseViewport.generated.h"

class ASABPreviewCharacter;

class USkeletalMesh;
class UAnimInstance;
class ASceneCapture2D;

UCLASS()
class SIMPLEACTORBROWSING_API UUI_ActorBrowseViewport : public UUserWidget
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<ASABPreviewCharacter> CharacterClass;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<ASceneCapture2D> Capture2DClass;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	FVector Position;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	float CameraOffset;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	float ZoomCoefficient;
public:
	UUI_ActorBrowseViewport(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct();

	virtual void NativeDestruct();

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime);

public:
	ASABPreviewCharacter* SpawnSABCharacter(USkeletalMesh *InMesh);

public:
	void Zoom(float InDeltaTime);
	void ResetCameraRotation();

protected:
	virtual FReply NativeOnMouseWheel(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);
	virtual FReply NativeOnPreviewMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);
	virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);

protected:
	UPROPERTY()
	ASABPreviewCharacter* PreviewCharacter;

	UPROPERTY()
	ASceneCapture2D* Capture2D;

	UPROPERTY()
	bool bPress;

	UPROPERTY()
	FVector2D LastScreenSpacePosition;

	UPROPERTY()
	float Capture2DXValue;
};
