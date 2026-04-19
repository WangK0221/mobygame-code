// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "Widget/SFilmstrip.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Input/SButton.h"

void SFilmstrip::Construct(const FArguments& InArgs)
{
	ShowTime = InArgs._ShowTime;
	ChangeTime = InArgs._ChangeTime;
	PlayStyle = InArgs._PlayStyle;
	OnLinkClicked = InArgs._OnLinkClicked;
	ChangeDeltaTime = 0.f;

	bHasImage = false;
	bFlip = false;
}

void SFilmstrip::SetWidget(TSharedRef<SWidget> InWidget)
{
	//FAnchors Anchors;
	//FMargin Margin;
	//
	////?????
	//int32 N = GetChildren()->Num();
	//
	////??ʼ?ƫ?
	//const FGeometry& InGeometry = GetTickSpaceGeometry();
	//FVector2D LocalSize = InGeometry.GetLocalSize();
	//Margin.Left = N * LocalSize.X + LocalSize.X / 2.0f + LocalSize.X;
	//Margin.Top = LocalSize.Y / 2.f;
	//
	////??ͼƬ???
	//Margin.Bottom = LocalSize.Y;
	//Margin.Right = LocalSize.X;
	//
	////???Slot
	//MySlots.Add(FDrawElement(&AddSlot()
	//.Anchors(Anchors)
	//.Offset(Margin)
	//[
	//	InWidget
	//]));
	//
	////??Ԫ??ĵ?ǰ?׶?
	//FDrawElement &DrawElement = MySlots.Last();
	//DrawElement.CurrentStage = Margin.Left - LocalSize.X;
	//DrawElement.StartPos = Margin.Left;
	//
	//bHasImage = true;
}

void SFilmstrip::SetImage(TAttribute<const FSlateBrush*> InImage,const FString &InLink)
{
	//TSharedPtr<SImage> Image = SNew(SImage);
	//Image->SetImage(InImage);
	//FAnchors Anchors;
	//FMargin Margin;

	////?????
	//int32 N = GetChildren()->Num();

	////??ʼ?ƫ?
	//const FGeometry& InGeometry = GetTickSpaceGeometry();
	//FVector2D LocalSize = InGeometry.GetLocalSize();
	//Margin.Left = N * LocalSize.X + LocalSize.X / 2.0f + LocalSize.X;
	//Margin.Top = LocalSize.Y / 2.f;

	////??ͼƬ???
	//Margin.Bottom = LocalSize.Y;
	//Margin.Right = LocalSize.X;

	////???Slot
	//MySlots.Add(FDrawElement(&AddSlot()
	//.Anchors(Anchors)
	//.Offset(Margin)
	//[
	//	SNew(SButton)
	//	.OnClicked(this, &SFilmstrip::OnClickedLinked, InLink)
	//	.ContentPadding(FMargin())
	//	.HAlign(EHorizontalAlignment::HAlign_Fill)
	//	.VAlign(EVerticalAlignment::VAlign_Fill)
	//	.Content()
	//	[
	//		Image.ToSharedRef()
	//	]
	//]));

	////??Ԫ??ĵ?ǰ?׶?
	//FDrawElement &DrawElement = MySlots.Last();
	//DrawElement.CurrentStage = Margin.Left - LocalSize.X;
	//DrawElement.StartPos = Margin.Left;

	//bHasImage = true;
}

void SFilmstrip::Previous()
{
	const float Len = GetTickSpaceGeometry().GetLocalSize().X;
	bFlip = true;
	if (PlayStyle == FFilmstripPlayType::FILMSTRIPPLAY_DEFAULT)
	{
		for (auto& Tmp : MySlots)
		{
			if ((int32)Tmp.CurrentStage >= (int32)(Tmp.StartPos - Len))
			{
				Tmp.CurrentStage = Tmp.EndStage;
				Tmp.ShowTimeCount = 0.f;
			}
			else
			{
				Tmp.CurrentStage += Len;
			}
		}
	}
	else if (PlayStyle == FFilmstripPlayType::FILMSTRIPPLAY_SURROUND)
	{

	}
}

void SFilmstrip::Nest()
{
	const float Len = GetTickSpaceGeometry().GetLocalSize().X;

	bFlip = false;
	if (PlayStyle == FFilmstripPlayType::FILMSTRIPPLAY_DEFAULT)
	{
		for (auto& Tmp : MySlots)
		{
			if ((int32)Tmp.CurrentStage <= (int32)Tmp.EndStage)
			{
				Tmp.CurrentStage = Tmp.StartPos - Len;
				Tmp.ShowTimeCount = 0.f;
			}
			else
			{
				Tmp.CurrentStage -= Len;
			}
		}
	}
	else if (PlayStyle == FFilmstripPlayType::FILMSTRIPPLAY_SURROUND)
	{

	}
}

void SFilmstrip::JumpToIndex(const int32 InIndex)
{
	int32 NumIndex = GetSlotsNum();
	int32 CurrentIndex = GetCurrentIndex();

	if (CurrentIndex == INDEX_NONE)
	{
		if (NumIndex > 0)
		{
			CurrentIndex = 0;
		}
	}

	if (InIndex >= 0 && InIndex < NumIndex)
	{
		if (CurrentIndex > InIndex)
		{
			for (int32 i = 0; i < (CurrentIndex - InIndex); i++)
			{
				Previous();
			}
		}
		else if (CurrentIndex < InIndex)
		{
			for (int32 i = 0; i < (InIndex - CurrentIndex ); i++)
			{
				Nest();
			}
		}
	}
}

int32 SFilmstrip::GetSlotsNum() const
{
	if (PlayStyle == FFilmstripPlayType::FILMSTRIPPLAY_DEFAULT)
	{
		for (auto& Tmp : MySlots)
		{
			const float Len = GetTickSpaceGeometry().GetLocalSize().X;
			if (Len != 0.f)
			{
				float CurrentLen = (Tmp.EndStage - Tmp.StartPos);

				return FMath::Abs(((int32)CurrentLen / (int32)Len));
			}

			break;
		}
	}
	else if (PlayStyle == FFilmstripPlayType::FILMSTRIPPLAY_SURROUND)
	{

	}

	return INDEX_NONE;
}

int32 SFilmstrip::GetCurrentIndex() const
{
	for (auto& Tmp : MySlots)
	{
		const float Len = GetTickSpaceGeometry().GetLocalSize().X;
		if (Len != 0.f)
		{
			float CurrentLen = 0.f;
			if (Tmp.CurrentStage > Tmp.StartPos)
			{
				CurrentLen = Tmp.CurrentStage - Tmp.StartPos;
			}
			else if (Tmp.CurrentStage  < Tmp.StartPos )
			{
				CurrentLen = Tmp.StartPos - Tmp.CurrentStage;
			}

			return ((int32)CurrentLen / (int32)Len - 1);
		}

		break;
	}

	return INDEX_NONE;
}

int32 SFilmstrip::OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
	//float Len = AllottedGeometry.GetLocalSize().X;
	//if (ChangeDeltaTime == 0.f)
	//{
	//	if (float * ChangeDeltaTimePtr = const_cast<float*>(&ChangeDeltaTime))
	//	{
	//		*ChangeDeltaTimePtr = Len * Args.GetDeltaTime() / ChangeTime;
	//	}
	//}
	//
	//if (bHasImage)
	//{
	//	if (bool* bHasImagePtr = const_cast<bool*>(&bHasImage))
	//	{
	//		*bHasImagePtr = false;
	//	}
	//	
	//	//?????nd
	//	for (auto& Tmp : MySlots)
	//	{
	//		if (FDrawElement* InSlot = const_cast<FDrawElement*>(&Tmp))
	//		{
	//			InSlot->EndStage = InSlot->StartPos - Len * MySlots.Num();
	//		}
	//	}
	//}
	//
	//if (PlayStyle == FFilmstripPlayType::FILMSTRIPPLAY_DEFAULT)
	//{
	//	if (!bFlip)
	//	{
	//		for (auto& Tmp : MySlots)
	//		{
	//			if (FDrawElement* InSlot = const_cast<FDrawElement*>(&Tmp))
	//			{
	//				FMargin Margin = InSlot->Slot->OffsetAttr.Get();
	//				Margin.Left -= ChangeDeltaTime;
	//				if (Margin.Left >= InSlot->CurrentStage)
	//				{
	//					//????߶???
	//					InSlot->Slot->Offset(Margin);
	//				}
	//				else
	//				{
	//					InSlot->ShowTimeCount += Args.GetDeltaTime();
	//					if (InSlot->ShowTimeCount >= ShowTime)
	//					{
	//						InSlot->ShowTimeCount = 0.f;						
	//
	//						if ((int32)InSlot->CurrentStage <= (int32)InSlot->EndStage)
	//						{
	//							InSlot->CurrentStage = InSlot->StartPos - Len;
	//							Margin.Left = InSlot->StartPos;
	//
	//							InSlot->Slot->Offset(Margin);
	//						}
	//						else
	//						{
	//							InSlot->CurrentStage -= Len;
	//						}
	//					}
	//					else
	//					{
	//						Margin.Left = InSlot->CurrentStage;
	//						InSlot->Slot->Offset(Margin);
	//					}
	//				}
	//			}
	//		}
	//	}
	//	else
	//	{
	//		for (auto& Tmp : MySlots)
	//		{
	//			if (FDrawElement* InSlot = const_cast<FDrawElement*>(&Tmp))
	//			{
	//				FMargin Margin = InSlot->Slot->OffsetAttr.Get();
	//				Margin.Left += ChangeDeltaTime;
	//				if (Margin.Left <= InSlot->CurrentStage)
	//				{
	//					//????߶???
	//					InSlot->Slot->Offset(Margin);
	//				}
	//				else
	//				{
	//					InSlot->ShowTimeCount += Args.GetDeltaTime();
	//					if (InSlot->ShowTimeCount >= ShowTime)
	//					{
	//						InSlot->ShowTimeCount = 0.f;
	//
	//						if ((int32)InSlot->CurrentStage <= (int32)InSlot->StartPos - Len)
	//						{
	//							InSlot->CurrentStage = InSlot->EndStage;
	//							Margin.Left = InSlot->EndStage - Len;
	//
	//							InSlot->Slot->Offset(Margin);
	//						}
	//						else
	//						{
	//							InSlot->CurrentStage += Len;
	//						}
	//					}
	//					else
	//					{
	//						Margin.Left = InSlot->CurrentStage;
	//						InSlot->Slot->Offset(Margin);
	//					}
	//				}
	//			}
	//		}
	//	}
	//}
	//else if (PlayStyle == FFilmstripPlayType::FILMSTRIPPLAY_SURROUND)
	//{
	//
	//}

	return SConstraintCanvas::OnPaint(Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled);
}

FReply SFilmstrip::OnClickedLinked(const FString InURL)
{
	if (OnLinkClicked.IsBound())
	{
		return OnLinkClicked.Execute(InURL);
	}
	
	return FReply::Unhandled();
}
