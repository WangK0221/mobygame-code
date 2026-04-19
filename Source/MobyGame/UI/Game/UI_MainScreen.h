// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../Core/UI_MainBase.h"
#include "UI_MainScreen.generated.h"

class UUI_MiniMap;

/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_MainScreen : public UUI_MainBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UUI_MiniMap> MiniMapSystem;

public:
	UUI_MainScreen(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct();

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime)override;

	virtual void NativeDestruct();

private:
	virtual void RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel);

	virtual void CancelMatchResponses(EMatchCancellationType MatchCancellationType);
};
