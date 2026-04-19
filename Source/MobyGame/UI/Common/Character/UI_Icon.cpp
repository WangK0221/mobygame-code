// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_Icon.h"
#include "Components/Image.h"
#include "SimpleTextureHelperBPLibrary.h"

void UUI_Icon::InitUserInfo(const FNetUserInfo &InUserInfo)
{
	UserInfo = InUserInfo;

	//??ʼHTTP??ͷ?
	StartIcon(UserInfo.Avatar);
}

void UUI_Icon::SetIconState(bool bShow)
{
	if (Icon)
	{
		Icon->SetIsEnabled(bShow);
	}
}

void UUI_Icon::StartIcon(const FString &InURL)
{
	if (!InURL.IsEmpty())
	{
		//???TTP???????Ƭ
		FSimpleHTTPBPResponseDelegate ResponseDelegate;
		ResponseDelegate.SimpleHttpRequestCompleteDelegate.BindDynamic(this, &UUI_Icon::DownloadComplete);

		FSimpleHttpManage::Get()->GetHTTP().GetObjectToMemory(ResponseDelegate, InURL);
	}
}

void UUI_Icon::DownloadComplete(const FSimpleHttpRequest Request, const FSimpleHttpResponse Response, bool bConnectedSuccessfully)
{
	if (Response.Content)
	{
		if (UTexture2D* InTexture = USimpleTextureHelperBPLibrary::Uint8ArrayToTexture2D(Response.Content->GetContent(), ESimpleImageFormat::SIMPLE_PNG))
		{
			if (Icon)
			{
				Icon->SetBrushFromTexture(InTexture);
			}	
		}
	}
}
