// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI_CoreBase.h"
#include "SimpleNetChannelType.h"
#include "UI_MainBase.generated.h"

enum class EMatchCancellationType :uint8;
class FSimpleChannel;
class UMobyGameInstance;

UCLASS()
class MOBYGAME_API UUI_MainBase : public UUI_CoreBase
{
	GENERATED_BODY()

public:
	UUI_MainBase(const FObjectInitializer& ObjectInitializer);

public:
	virtual void NativeConstruct();

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime)override;

	virtual void NativeDestruct();

protected:
	void BindClientRcv();

	virtual void RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel);

	UFUNCTION()
	virtual void LinkServerInfo(ESimpleNetErrorType InType, const FString& InMsg);

	virtual void CancelMatchResponses(EMatchCancellationType MatchCancellationType);

protected:
	FDelegateHandle RecvDelegate;

	UPROPERTY()
	TWeakObjectPtr<UMobyGameInstance> MobyGameInstancePtr;
};
