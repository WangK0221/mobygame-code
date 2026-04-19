// Fill out your copyright notice in the Description page of Project Settings.

#include "UMG/UI_ActorBrowseViewport.h"
#include "Actor/SABPreviewCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SceneCapture2D.h"
#include "Kismet/KismetMathLibrary.h"

UUI_ActorBrowseViewport::UUI_ActorBrowseViewport(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	PreviewCharacter = NULL;
	bPress = false;
	ZoomCoefficient = 50.f;
	CameraOffset = 140.f;
}

void UUI_ActorBrowseViewport::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
}

void UUI_ActorBrowseViewport::ResetCameraRotation()
{
	if (PreviewCharacter && Capture2D)
	{
		FVector Point = PreviewCharacter->GetActorLocation();
		Point.Z += 40.f;

		//看向目标
		FRotator NewRot = UKismetMathLibrary::FindLookAtRotation(
			Capture2D->GetActorLocation(),
			Point);

		Capture2D->SetActorRotation(NewRot);
	}
}

ASABPreviewCharacter* UUI_ActorBrowseViewport::SpawnSABCharacter(USkeletalMesh* InMesh)
{
	if (InMesh)
	{
		FActorSpawnParameters ActorSpawnParameters;
		ActorSpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		if (!PreviewCharacter)
		{	
			//生成对象
			if (CharacterClass)
			{
				if (ASABPreviewCharacter* InCharacter = GetWorld()->SpawnActor<ASABPreviewCharacter>(
					CharacterClass, Position, FRotator::ZeroRotator, ActorSpawnParameters))
				{
					if (USkeletalMeshComponent* InSkeletalMeshComponent = InCharacter->GetMesh())
					{
						InSkeletalMeshComponent->SetSkeletalMesh(InMesh);
					}

					PreviewCharacter = InCharacter;
				}
			}
		}
		else
		{
			PreviewCharacter->GetMesh()->SetSkeletalMesh(InMesh);
		}

		if (!Capture2D)
		{
			//生产相机
			if (Capture2DClass)
			{
				FVector NewPosition = Position;
				NewPosition.X += CameraOffset;
				NewPosition.Z += 40.f;

				if (ASceneCapture2D* InCapture2D = GetWorld()->SpawnActor<ASceneCapture2D>(
					Capture2DClass, NewPosition, FRotator::ZeroRotator, ActorSpawnParameters))
				{
					Capture2D = InCapture2D;

					//重置相机旋转
					ResetCameraRotation();

					//捕捉到x轴详细
					Capture2DXValue = Capture2D->GetActorLocation().X;
				}
			}
		}
	}

	return PreviewCharacter;
}

void UUI_ActorBrowseViewport::NativeConstruct()
{
	Super::NativeConstruct();

}

void UUI_ActorBrowseViewport::NativeDestruct()
{
	Super::NativeDestruct();

	if (PreviewCharacter)
	{
		PreviewCharacter->Destroy();
	}

	if (Capture2D)
	{
		Capture2D->Destroy();
	}
}

FReply UUI_ActorBrowseViewport::NativeOnPreviewMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	bPress = true;
	
	LastScreenSpacePosition = InMouseEvent.GetScreenSpacePosition();

	return Super::NativeOnPreviewMouseButtonDown(InGeometry, InMouseEvent);
}

FReply UUI_ActorBrowseViewport::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	bPress = false;

	return Super::NativeOnMouseButtonUp(InGeometry, InMouseEvent);
}

FReply UUI_ActorBrowseViewport::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	auto Handle = Super::NativeOnMouseMove(InGeometry, InMouseEvent);

	if (bPress)
	{
		if (PreviewCharacter)
		{
			FVector2D ScreenSpacePosition = InMouseEvent.GetScreenSpacePosition();

			FVector2D GestureDelta = ScreenSpacePosition - LastScreenSpacePosition;
			
			FRotator CharacterMeshRotation = PreviewCharacter->GetMesh()->GetComponentRotation();
			CharacterMeshRotation.Yaw -= GestureDelta.X;

			PreviewCharacter->GetMesh()->SetWorldRotation(CharacterMeshRotation);

			LastScreenSpacePosition = InMouseEvent.GetScreenSpacePosition();
		}
	}

	return Handle;
}

FReply UUI_ActorBrowseViewport::NativeOnMouseWheel(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseWheel(InGeometry, InMouseEvent);

	Zoom(InMouseEvent.GetGestureDelta().Y);

	return FReply::Handled();
}

void UUI_ActorBrowseViewport::Zoom(float InDeltaTime)
{
	if (Capture2D)
	{
		float MaxX = Capture2DXValue + ZoomCoefficient;
		float MinX = Capture2DXValue - ZoomCoefficient;

		FVector Capture2DLocation = Capture2D->GetActorLocation();

		if (FMath::IsNearlyEqual(InDeltaTime, 1.f, 0.001f))
		{
			if (Capture2DLocation.X < MaxX)
			{
				Capture2DLocation.X += 6.f;
			}
		}
		else if (FMath::IsNearlyEqual(InDeltaTime, -1.f, 0.001f))
		{
			if (Capture2DLocation.X > MinX)
			{
				Capture2DLocation.X -= 6.f;	
			}
		}

		Capture2D->SetActorLocation(Capture2DLocation);

		//重置相机旋转
		ResetCameraRotation();
	}
}