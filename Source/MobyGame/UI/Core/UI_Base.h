// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../MobyGameHUD.h"
#include "Blueprint/UserWidget.h"
#include "UI_Base.generated.h"

class AMobyGamePlayerState;
class AMobyGameState;
class UWidgetAnimation;
class UUI_Tip;

/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_Base : public UUserWidget
{
	GENERATED_BODY()
	
	//?ʾ?
	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<UUI_Tip> TipClass;

public:
	UUI_Base(const FObjectInitializer& ObjectInitializer);

	UWidgetAnimation* GetNameWidgetAnimation(const FString& WidgetAnimationName) const;

	AMobyGameHUD* GetHUD();

	AMobyGamePlayerState* GetPlayerState();
	AMobyGameState* GetGameState();

	FORCEINLINE int64 GetPlayerID() { return PlayerID;}
	void SetPlayerID(int64 InPlayerID);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = Tip)
	virtual UWidget* GetTip();

public:
	void LogPrint(const FText& InContent);
	void ErrorPrint(const FText& InContent);
	void WarningPrint(const FText& InContent);
	void CommonPrint(const FText& InContent);

	void Print(const FName& InContent);
	void Print(const FText& InContent);
	void Print(const FString& InContent);

	void CreateWindows(const FText& InButtonName, const FText& InButtonContent, uint8 InProtocol);

protected:
	UPROPERTY()
	int64 PlayerID;

	UPROPERTY()
	UUI_Tip* TipPtr;
};
