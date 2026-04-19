// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_CharacterElement.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "../../../../Room/RoomPlayerController.h"

void UUI_CharacterElement::ClickedIt()
{
	if (ARoomPlayerController *InPlayerController = GetCurrentPlayerController<ARoomPlayerController>())
	{
		InPlayerController->SpawnPreviewActorOnServer(CharacterInfoID);
	}
}
