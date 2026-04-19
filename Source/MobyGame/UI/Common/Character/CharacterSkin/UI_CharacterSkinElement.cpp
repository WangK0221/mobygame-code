// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_CharacterSkinElement.h"
#include "UI_CharacterSkinList.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Border.h"
#include "../../../Hall/Shopping/UI_Shopping.h"
//#include "../../../../Hall/UI_SelectMain.h"

UUI_CharacterSkinElement::UUI_CharacterSkinElement(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{

}

void UUI_CharacterSkinElement::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (CharacterSkinList.IsValid())
	{
		UCanvasPanelSlot *CanvasPanelSlot = Cast<UCanvasPanelSlot>(Slot);

		if (CanvasPanelSlot)
		{
			float A = CanvasPanelSlot->GetPosition().X + (CanvasPanelSlot->GetSize().X / 2);

			//????????е?
			FVector2D B = CharacterSkinList->GetLocalSize() / 2;

			float C = A - B.X;

			//?????
			float D = (B.X - FMath::Abs(C)) / B.X;

			FVector2D E = FMath::Vector2DInterpTo(GetRenderTransform().Scale, FVector2D(D, D), InDeltaTime, 20.f);

			//???Ⱦ?ؼ????
			SetRenderScale(E);

			//???Ⱦ?ؼ?͸???
			if (WidgetBorder)
			{
				WidgetBorder->SetContentColorAndOpacity(FLinearColor(1.f, 1.f, 1.f, D));
			}

			//??????????????м?
			if (FMath::IsNearlyEqual(A,B.X,50.f))
			{
				CharacterSkinList->SetID(CanvasPanelSlot);
			}	
		}
	}
}

void UUI_CharacterSkinElement::SetCharacterSkinList(UUI_CharacterSkinList *NewSkinUI)
{
	CharacterSkinList = NewSkinUI;
}

void UUI_CharacterSkinElement::ClickedIt()
{
	//if (GetCurrentPlayerController<AH_PlayerController>())
	//{
	//	//??????
	//	GetCurrentPlayerController<AH_PlayerController>()->SpawnPreviewActor(CharacterInfoID, CharacterSkinID, true);

	//	UpdateSkin<UUI_SelectMain>();
	//	UpdateSkin<UUI_Shopping>();
	//}
}
