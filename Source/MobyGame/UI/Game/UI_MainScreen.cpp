// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_MainScreen.h"
#include "MobyGame/MobyGameInstance.h"

UUI_MainScreen::UUI_MainScreen(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{

}

void UUI_MainScreen::NativeConstruct()
{
	Super::NativeConstruct();

	//????еĴ????
	BindClientRcv();
}

void UUI_MainScreen::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

#if WITH_EDITOR
	if (MobyGameInstancePtr.IsValid())
	{
		//??ͻ????????ģ????
		MobyGameInstancePtr->TickSimulateLink(InDeltaTime);
	}
#endif
}

void UUI_MainScreen::NativeDestruct()
{
	Super::NativeDestruct();
}

void UUI_MainScreen::RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel)
{
	Super::RecvProtocol(ProtocolNumber, Channel);
}

void UUI_MainScreen::CancelMatchResponses(EMatchCancellationType MatchCancellationType)
{
	Super::CancelMatchResponses(MatchCancellationType);
}
