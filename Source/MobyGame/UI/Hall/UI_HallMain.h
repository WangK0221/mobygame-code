// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../Core/UI_MainBase.h"
#include "UI_HallMain.generated.h"

UCLASS()
class MOBYGAME_API UUI_HallMain : public UUI_MainBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	class UUI_Bound *UI_Bound;
	
	UPROPERTY(meta = (BindWidget))
	class UUI_FriendList *UI_FriendList;

	//UPROPERTY(meta = (BindWidget))
	//class UUI_Chat *UI_Chat;

	UPROPERTY(meta = (BindWidget))
	class UUI_WidgetArray *UI_WidgetArray;

	UPROPERTY(meta = (BindWidget))
	class UUI_GameCount *UI_GameCount;

	UPROPERTY(meta = (BindWidget))
	class UUI_WaitPeople *UI_WaitPeople;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_Shopping> ShoppingClass;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_Rune> RuneClass;

	/*UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_Course> TurtorialClass;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_GameSettings> GameSettingsClass;*/

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_SocialInteraction> TeamClass;
	
	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_HallChat> HallChatClass;
public:

	virtual void NativeConstruct();

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime)override;

	virtual void NativeDestruct();

	void OpenHallMain();

	void CloseHallMain();

	void OpenFriendList();

	void CloseFriendList();

	void WidgetArrayMove();

	void WidgetArrayEnd();

	void OpenWaitPeople();

	void CloseWaitPeople();

	void OpenGameCount();

	void CloseGameCount();

	void CreateShoppings();

	void CreateTurtorial();

	void CreateGameSettings();

	void CreateRune();

	void CreateTeam();

	void CreateChatWindow();

	void CreatePlayerDataPage();

	void ClosePlayerDataPage();

	void OpenWidgetArray();

	void CloseWidgetArray();

	UFUNCTION()
	void Ready();

	UFUNCTION()
	void CancelMatching();

	UFUNCTION()
	void CallQuickMatch();

	UFUNCTION()
	void OpenFriendListAnimationFinish();

	UFUNCTION()
	void CloseFriendListAnimationFinish();

	UFUNCTION()
	void CloseWidgetArraAnimationFinish();

	UFUNCTION()
	void CloseHallMainAnimationFinish();

	bool IsFriendListOpen();
	bool IsWidgetArrayOpen();

private:
	virtual void RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel);

	virtual void CancelMatchResponses(EMatchCancellationType MatchCancellationType);
};
