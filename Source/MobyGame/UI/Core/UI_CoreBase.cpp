// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_CoreBase.h"
#include "Animation/WidgetAnimation.h"
#include "Components/Slider.h"

UUI_CoreBase::UUI_CoreBase(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{

}

void UUI_CoreBase::SetSliderBindFunction(USlider* TmpSlider)
{
	check(TmpSlider != nullptr);

	TmpSlider->OnValueChanged.AddDynamic(this, &UUI_CoreBase::ChangedValue);
}
