// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../Core/UI_Base.h"
#include "UI_KillMsg.generated.h"

class UTextBlock;
class UImage;
struct FKillNetPackage;
/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_KillMsg : public UUI_Base
{
	GENERATED_BODY()
	
	//????
	UPROPERTY(meta = (BindWidget))
	UTextBlock* KillerNameText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* KilledTypeText;

	//??ɱ?
	UPROPERTY(meta = (BindWidget))
	UTextBlock* KilledNameText;

	UPROPERTY(meta = (BindWidget))
	UImage* KilledIcon;

	UPROPERTY(meta = (BindWidget))
	UImage* KillerIcon;

public:
	virtual void NativeConstruct() override;

	void UpdateSlot();

protected:
	void Kill(const FKillNetPackage& NetPackage, const FText& killName);
	void SerialKill(const FKillNetPackage& NetPackage, const FText& killName);
	void AchievementKill(const FKillNetPackage& NetPackage, const FText& killName);

	void Show();

	UFUNCTION()
	void BindDelegate();
};
