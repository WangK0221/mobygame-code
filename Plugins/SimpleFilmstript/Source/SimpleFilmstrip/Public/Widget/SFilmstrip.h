// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Input/Reply.h"
#include "../FilmstripType.h"
#include "Widgets/Layout/SConstraintCanvas.h"

DECLARE_DELEGATE_RetVal_OneParam(FReply,FOnLinkClicked,const FString)
/**
 *
 */
class SIMPLEFILMSTRIP_API SFilmstrip : public SConstraintCanvas
{
public:
	SLATE_BEGIN_ARGS(SFilmstrip)
		:_ShowTime(4.f)
		,_ChangeTime(1.6f)
		,_PlayStyle(FFilmstripPlayType::FILMSTRIPPLAY_DEFAULT)
	{ }

	SLATE_ARGUMENT(float, ShowTime)
	SLATE_ARGUMENT(float, ChangeTime)
	SLATE_ARGUMENT(FFilmstripPlayType, PlayStyle)

	SLATE_EVENT(FOnLinkClicked, OnLinkClicked)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	void SetImage(TAttribute<const FSlateBrush*> InImage, const FString& InLink = "");

	void SetWidget(TSharedRef<SWidget> InWidget);

	virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;

public:
	FOnLinkClicked OnLinkClicked;
public:
	void Previous();
	void Nest();
	void JumpToIndex(const int32 InIndex);
	int32 GetSlotsNum()const;
	int32 GetCurrentIndex()const;
protected:
	struct FDrawElement
	{
		FDrawElement(FSlot *InSlot)
			:Slot(InSlot)
			, CurrentStage(0.f)
			, ShowTimeCount(0.f)
			, EndStage(0.f)
			, StartPos(0.f)
		{}

		FSlot* Slot;
		float CurrentStage;
		float ShowTimeCount;

		float EndStage;
		float StartPos;
	};
	TArray<FDrawElement> MySlots;

	FReply OnClickedLinked(const FString InURL);
private:
	float ShowTime;
	float ChangeTime;
	float ChangeDeltaTime;
	bool  bHasImage;
	FFilmstripPlayType PlayStyle;
	bool bFlip;
};
