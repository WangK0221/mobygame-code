// Copyright (C) RenZhai.2023.All Rights Reserved.


#include "UI_InformationBar.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"

void UUI_InformationBar::NativeConstruct()
{
	Super::NativeConstruct();
}

void UUI_InformationBar::SetTitle(const FString& Msg)
{
	Title->SetText(FText::FromString(Msg));
}

void UUI_InformationBar::SetLv(int32 InLv)
{
	Lv->SetText(FText::Format(NSLOCTEXT("CharacterLV", "CharacterDataLV", "{0}"), InLv));
}

void UUI_InformationBar::SetMana(float InPercentage)
{
	Mana->SetPercent(InPercentage);
}
