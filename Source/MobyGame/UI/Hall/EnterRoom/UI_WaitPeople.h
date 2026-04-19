// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../Core/UI_CoreBase.h"
#include "MobyNetDataStruct.h"
#include "../../../MobyGameType.h"
#include "UI_WaitPeople.generated.h"

class UButton;
class UTextBlock;
class UHorizontalBox;
class UUI_Icon;

UCLASS()
class MOBYGAME_API UUI_WaitPeople : public UUI_CoreBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	UButton *SureButton;
	
	UPROPERTY(meta = (BindWidget))
	UButton *ReturnButton;

	UPROPERTY(meta = (BindWidget))
	UTextBlock *CountTime;

	UPROPERTY(meta = (BindWidget))
	UHorizontalBox *RedTeam;

	UPROPERTY(meta = (BindWidget))
	UHorizontalBox *BlueTeam;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<UUI_Icon> IconClass;
public:
	UUI_WaitPeople(const FObjectInitializer& ObjectInitializer);

	void InitPeople(const ETeamType &InTeamType,const TArray<FNetUserInfo> &UserInfo);

	void InitPlayerIcon(uint32 InUserID);

	virtual void NativeConstruct();

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime)override;

	UFUNCTION()
	void SureButtonClicked();

	UFUNCTION()
	void ReturnButtonClicked();

	void CountDown();

	void ResetWaitPeople();

private:
	float ClientCountTime;
	bool bCountDown;
};
