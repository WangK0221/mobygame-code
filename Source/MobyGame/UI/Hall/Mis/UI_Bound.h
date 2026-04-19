// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../Core/UI_CoreBase.h"
#include "MobyNetDataStruct.h"
#include "SimpleHTTPManage.h"
#include "UI_Bound.generated.h"

class UButton;
class UTextBlock;
class UImage;
class UProgressBar;

UCLASS()
class MOBYGAME_API UUI_Bound : public UUI_CoreBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	 UButton *TeamButton;

	UPROPERTY(meta = (BindWidget))
	 UButton *RuneButton;

	UPROPERTY(meta = (BindWidget))
	 UButton *ShoppingButton;

	UPROPERTY(meta = (BindWidget))
	 UButton *TurtorialButton;

	UPROPERTY(meta = (BindWidget))
	 UButton *ProducerButton;

	UPROPERTY(meta = (BindWidget))
	 UButton *FriendButton;

	UPROPERTY(meta = (BindWidget))
	 UButton *SettingsButton;

	UPROPERTY(meta = (BindWidget))
	 UImage *PlayerICO;
	
	UPROPERTY(meta = (BindWidget))
	 UProgressBar *ExpBar;

	UPROPERTY(meta = (BindWidget))
	 UTextBlock *PlayerNameAndLevel;

	UPROPERTY(meta = (BindWidget))
	 UTextBlock *Gold;

	UPROPERTY(meta = (BindWidget))
	 UTextBlock *CashPoint;

public:
	virtual void NativeConstruct();

	virtual void NativeDestruct();

	void InitUserInfo(const FNetUserInfo& InUserInfo);

	UFUNCTION()
		void Team();

	UFUNCTION()
		void Rune();

	UFUNCTION()
		void Shopping();

	UFUNCTION()
		void Tutorial();

	UFUNCTION()
		void Web();

	UFUNCTION()
		void Friend();

	UFUNCTION()
		void Settings();

	UFUNCTION()
		void OnHoveredTeam();

	UFUNCTION()
		void OnHoveredSettings();

	UFUNCTION()
		void OnHoveredWeb();

	UFUNCTION()
		void OnHoveredRune();

	UFUNCTION()
		void OnHoveredShopping();

	UFUNCTION()
		void OnHoveredTutorial();

	UFUNCTION()
		void OnHoveredFriend();

	UFUNCTION()
	void DownloadComplete(const FSimpleHttpRequest Request, const FSimpleHttpResponse Response, bool bConnectedSuccessfully);

	void SetExpValue(float Val);

	void SetPlayerNameAndLevel(FText LevelAndName);

	void SetPlayerICO(UTexture2D *ICOTexture);

	void SetGold(FText NewGold);

	void SetCashPoint(FText MewCashPoint);

	FORCEINLINE UButton *GetFriendButton() { return FriendButton;}
};
