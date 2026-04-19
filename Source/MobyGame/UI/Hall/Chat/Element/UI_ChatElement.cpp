// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_ChatElement.h"
#include "../UI_HallChat.h"
#include "../../UI_HallMain.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Engine/Texture2D.h"

void UUI_ChatElement::NativeConstruct()
{
	Super::NativeConstruct();

	PlayerButton->OnReleased.AddDynamic(this, &UUI_ChatElement::ClickedChat);
}

void UUI_ChatElement::SetText(const FText &NewText)
{
	if (ContentText)
	{
		ContentText->SetText(NewText);
	}
}

void UUI_ChatElement::SetTexture(UTexture2D *NewTexture)
{
	if (PlayerICO)
	{
		PlayerICO->SetBrushFromTexture(NewTexture);
	}
}

void UUI_ChatElement::SetPlayerUniqueID(uint32 CurrentPlayerUniqueID)
{
	PlayerUniqueID = CurrentPlayerUniqueID;
}

void UUI_ChatElement::ClickedChat()
{
	if (GetParents<UUI_HallChat>())
	{
		if (GetParents<UUI_HallChat>()->GetParents<UUI_HallMain>())
		{
			GetParents<UUI_HallChat>()->GetParents<UUI_HallMain>()->CreatePlayerDataPage();
		}
	}
}
