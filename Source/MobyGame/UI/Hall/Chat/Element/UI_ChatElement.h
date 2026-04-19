// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
//#include "ChatCacheWidthFriend.h"
//#include "AnalysisCacheList.h"
#include "../../../Core/UI_CoreBase.h"
#include "UI_ChatElement.generated.h"

class FChatCacheByFriend;
class UImage;
class UButton;
class UTextBlock;

UCLASS()
class MOBYGAME_API UUI_ChatElement : public UUI_CoreBase
{
	GENERATED_BODY()

	UPROPERTY(meta = (BindWidget))
		UTextBlock *ContentText;

	UPROPERTY(meta = (BindWidget))
		UImage *PlayerICO;
	
	UPROPERTY(meta = (BindWidget))
		UButton *PlayerButton;
public:

	virtual void NativeConstruct();

	void SetText(const FText &NewText);
	void SetTexture(UTexture2D *NewTexture);
	void SetPlayerUniqueID(uint32 CurrentPlayerUniqueID);

	UFUNCTION()
	void ClickedChat();

	FORCEINLINE uint32 GetPlayerUniqueID() const { return PlayerUniqueID; }

private:
	uint32 PlayerUniqueID;

	//????
//	FFriendChatCache FriendChatCache;
};
