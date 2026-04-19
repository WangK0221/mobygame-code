// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_BaseCharacterElement.h"
#include "Components/Button.h"
#include "Components/Image.h"

UUI_BaseCharacterElement::UUI_BaseCharacterElement(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	CharacterInfoID = INDEX_NONE;
	CharacterSkinID = INDEX_NONE;
}

void UUI_BaseCharacterElement::NativeConstruct()
{
	Super::NativeConstruct();

	ClickedButton->OnPressed.AddDynamic(this, &UUI_BaseCharacterElement::ClickedIt);
}

void UUI_BaseCharacterElement::SetImageByTexture2D(UTexture2D* NewTexture)
{
	if (CharacterImage)
	{ 
		CharacterImage->SetBrushFromTexture(NewTexture);
	}
}
