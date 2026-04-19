// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_Bound.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "../UI_HallMain.h"
#include "MobyGame/Hall/MobaGameHallPlayerController.h"
#include "SimpleTextureHelperType.h"
#include "SimpleTextureHelperBPLibrary.h"
#include "SimpleHTTPType.h"

void UUI_Bound::NativeConstruct()
{
	Super::NativeConstruct();

	if (TeamButton)
	{
		TeamButton->OnReleased.AddDynamic(this, &UUI_Bound::Team);
		TeamButton->OnHovered.AddDynamic(this, &UUI_Bound::OnHoveredTeam);
	}

	if (SettingsButton)
	{
		SettingsButton->OnReleased.AddDynamic(this, &UUI_Bound::Settings);
		SettingsButton->OnHovered.AddDynamic(this, &UUI_Bound::OnHoveredSettings);
	}

	if (RuneButton)
	{
		RuneButton->OnReleased.AddDynamic(this, &UUI_Bound::Rune);
		RuneButton->OnHovered.AddDynamic(this, &UUI_Bound::OnHoveredRune);
	}

	if (TurtorialButton)
	{
		TurtorialButton->OnReleased.AddDynamic(this, &UUI_Bound::Tutorial);
		TurtorialButton->OnHovered.AddDynamic(this, &UUI_Bound::OnHoveredTutorial);
	}

	if (ShoppingButton)
	{
		ShoppingButton->OnReleased.AddDynamic(this, &UUI_Bound::Shopping);
		ShoppingButton->OnHovered.AddDynamic(this, &UUI_Bound::OnHoveredShopping);
	}
		
	if (FriendButton)
	{
		FriendButton->OnReleased.AddDynamic(this, &UUI_Bound::Friend);
		FriendButton->OnHovered.AddDynamic(this, &UUI_Bound::OnHoveredFriend);
	}

	if (ProducerButton)
	{
		ProducerButton->OnReleased.AddDynamic(this, &UUI_Bound::Web);
		ProducerButton->OnHovered.AddDynamic(this, &UUI_Bound::OnHoveredWeb);
	}
}

void UUI_Bound::DownloadComplete(const FSimpleHttpRequest Request, const FSimpleHttpResponse Response, bool bConnectedSuccessfully)
{
	if (Response.Content)
	{
		if (UTexture2D* InTexture = USimpleTextureHelperBPLibrary::Uint8ArrayToTexture2D(Response.Content->GetContent(), ESimpleImageFormat::SIMPLE_PNG))
		{
			PlayerICO->SetBrushFromTexture(InTexture);
		}
	}
}

void UUI_Bound::InitUserInfo(const FNetUserInfo &InUserInfo)
{	
	Gold->SetText(FText::FromString(FString::FromInt(InUserInfo.Gold)));
	CashPoint->SetText(FText::FromString(FString::FromInt(InUserInfo.RenzhaiGold)));
	PlayerNameAndLevel->SetText(FText::FromString(InUserInfo.UserName));

	if (!InUserInfo.Avatar.IsEmpty())
	{
		//???TTP???????Ƭ
		FSimpleHTTPBPResponseDelegate ResponseDelegate;
		ResponseDelegate.SimpleHttpRequestCompleteDelegate.BindDynamic(this, &UUI_Bound::DownloadComplete);

		FSimpleHttpManage::Get()->GetHTTP().GetObjectToMemory(ResponseDelegate, InUserInfo.Avatar);
	}
}

void UUI_Bound::NativeDestruct()
{
	Super::NativeDestruct();
}

void UUI_Bound::Team()
{
	if (GetParents<UUI_HallMain>())
	{
		GetParents<UUI_HallMain>()->CreateTeam();
	}
}

void UUI_Bound::Rune()
{
	if (GetParents<UUI_HallMain>())
	{
		GetParents<UUI_HallMain>()->CreateRune();
	}
}

void UUI_Bound::Shopping()
{
	if (GetParents<UUI_HallMain>())
	{
		GetParents<UUI_HallMain>()->CreateShoppings();
	}
}

void UUI_Bound::Tutorial()
{
	if (GetParents<UUI_HallMain>())
	{
		GetParents<UUI_HallMain>()->CreateTurtorial();
	}
}

void UUI_Bound::Web()
{

}

void UUI_Bound::Friend()
{
	if (GetParents<UUI_HallMain>())
	{
		if (GetParents<UUI_HallMain>()->IsFriendListOpen())
		{
			GetParents<UUI_HallMain>()->CloseFriendList();
		}
		else
		{
			GetParents<UUI_HallMain>()->OpenFriendList();
		}
	}
}

void UUI_Bound::Settings()
{
	if (GetParents<UUI_HallMain>())
	{
		GetParents<UUI_HallMain>()->CreateGameSettings();
	}
}

void UUI_Bound::OnHoveredTeam()
{
	if (GetCurrentPlayerController<AMobaGameHallPlayerController>() &&
		GetCurrentPlayerController<AMobaGameHallPlayerController>()->GetCurrentCameraState() != ECameraArray::TeamCamera)
	{
		GetCurrentPlayerController<AMobaGameHallPlayerController>()->PlayCurrentCameraAnimation(ECameraArray::TeamCamera);
	}
}

void UUI_Bound::OnHoveredSettings()
{
	if (GetCurrentPlayerController<AMobaGameHallPlayerController>() &&
		GetCurrentPlayerController<AMobaGameHallPlayerController>()->GetCurrentCameraState() != ECameraArray::GameSettings)
	{
		GetCurrentPlayerController<AMobaGameHallPlayerController>()->PlayCurrentCameraAnimation(ECameraArray::GameSettings);
	}
}

void UUI_Bound::OnHoveredWeb()
{
	if (GetCurrentPlayerController<AMobaGameHallPlayerController>() &&
		GetCurrentPlayerController<AMobaGameHallPlayerController>()->GetCurrentCameraState() != ECameraArray::CameraWeb)
	{
		GetCurrentPlayerController<AMobaGameHallPlayerController>()->PlayCurrentCameraAnimation(ECameraArray::CameraWeb);
	}
}

void UUI_Bound::OnHoveredRune()
{
	if (GetCurrentPlayerController<AMobaGameHallPlayerController>() &&
		GetCurrentPlayerController<AMobaGameHallPlayerController>()->GetCurrentCameraState() != ECameraArray::RuneCamera)
	{
		GetCurrentPlayerController<AMobaGameHallPlayerController>()->PlayCurrentCameraAnimation(ECameraArray::RuneCamera);
	}
}

void UUI_Bound::OnHoveredShopping()
{
	if (GetCurrentPlayerController<AMobaGameHallPlayerController>() &&
		GetCurrentPlayerController<AMobaGameHallPlayerController>()->GetCurrentCameraState() != ECameraArray::ShoppingCamera)
	{
		GetCurrentPlayerController<AMobaGameHallPlayerController>()->PlayCurrentCameraAnimation(ECameraArray::ShoppingCamera);
	}
}

void UUI_Bound::OnHoveredTutorial()
{
	if (GetCurrentPlayerController<AMobaGameHallPlayerController>() &&
		GetCurrentPlayerController<AMobaGameHallPlayerController>()->GetCurrentCameraState() != ECameraArray::TutorialCamera)
	{
		GetCurrentPlayerController<AMobaGameHallPlayerController>()->PlayCurrentCameraAnimation(ECameraArray::TutorialCamera);
	}
}

void UUI_Bound::OnHoveredFriend()
{
	if (GetCurrentPlayerController<AMobaGameHallPlayerController>() &&
		GetCurrentPlayerController<AMobaGameHallPlayerController>()->GetCurrentCameraState() != ECameraArray::FriendList)
	{
		GetCurrentPlayerController<AMobaGameHallPlayerController>()->PlayCurrentCameraAnimation(ECameraArray::FriendList);
	}
}

void UUI_Bound::SetExpValue(float Val)
{
	if (ExpBar)
	{
		ExpBar->SetPercent(Val);
	}
}

void UUI_Bound::SetPlayerNameAndLevel(FText LevelAndName)
{	
	if (PlayerNameAndLevel)
	{
		PlayerNameAndLevel->SetText(LevelAndName);
	}
}

void UUI_Bound::SetPlayerICO(UTexture2D *ICOTexture)
{
	if (PlayerICO && ICOTexture)
	{
		PlayerICO->SetBrushFromTexture(ICOTexture);
	}
}

void UUI_Bound::SetGold(FText NewGold)
{
	if (Gold)
	{
		Gold->SetText(NewGold);
	}
}

void UUI_Bound::SetCashPoint(FText MewCashPoint)
{
	if (CashPoint)
	{
		CashPoint->SetText(MewCashPoint);
	}
}
