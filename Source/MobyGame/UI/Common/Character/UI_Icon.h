// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../Core/UI_Base.h"
#include "SimpleHTTPManage.h"
#include "MobyNetDataStruct.h"
#include "UI_Icon.generated.h"

class UImage;
/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_Icon : public UUI_Base
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	UImage *Icon;

public:

	void SetIconState(bool bShow);

	void StartIcon(const FString &InURL);
	void InitUserInfo(const FNetUserInfo &InUserInfo);

	UFUNCTION()
	void DownloadComplete(const FSimpleHttpRequest Request, const FSimpleHttpResponse Response, bool bConnectedSuccessfully);

	FORCEINLINE uint32 GetUserID() {return UserInfo.UserID;}
private:
	FNetUserInfo UserInfo;
};
