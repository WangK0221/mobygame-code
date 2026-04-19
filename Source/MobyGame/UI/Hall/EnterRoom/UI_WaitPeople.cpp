// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_WaitPeople.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/HorizontalBox.h"
#include "../UI_HallMain.h"
#include "../../Common/Character/UI_Icon.h"
#include "../../../Hall/MobaGameHallPlayerController.h"
#include "MobyGame/Common/MethodUnit.h"

UUI_WaitPeople::UUI_WaitPeople(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	ClientCountTime = 10.f;
	bCountDown = false;
}

void UUI_WaitPeople::InitPlayerIcon(uint32 InUserID)
{
	auto CheckTeam = [&](UHorizontalBox *InBoxTeam)->bool
	{
		for (int32 i = 0; i < InBoxTeam->GetChildrenCount(); i++)
		{
			if (UUI_Icon *InIcon = Cast<UUI_Icon>(InBoxTeam->GetChildAt(i)))
			{
				if (InIcon->GetUserID() == InUserID)
				{
					InIcon->SetIconState(true);
					return true;
				}
			}
		}

		return false;
	};

	if (!CheckTeam(RedTeam))
	{
		CheckTeam(BlueTeam);
	}
}

void UUI_WaitPeople::NativeConstruct()
{
	Super::NativeConstruct();

	SureButton->OnPressed.AddDynamic(this, &UUI_WaitPeople::SureButtonClicked);
	ReturnButton->OnPressed.AddDynamic(this, &UUI_WaitPeople::ReturnButtonClicked);
}

void UUI_WaitPeople::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (bCountDown)
	{
		ClientCountTime -= InDeltaTime;
		if (ClientCountTime <= 0.f)
		{
			bCountDown = false;
		}
		else
		{
			CountTime->SetText(FText::FromString(MethodUnit::GetCurrentCount(ClientCountTime)));
		}
	}
}

void UUI_WaitPeople::SureButtonClicked()
{
	if (GetParents<UUI_HallMain>())
	{
		GetParents<UUI_HallMain>()->Ready();

		SureButton->SetIsEnabled(false);
		ReturnButton->SetIsEnabled(false);
	}
}

void UUI_WaitPeople::ReturnButtonClicked()
{
	if (GetParents<UUI_HallMain>())
	{
		GetParents<UUI_HallMain>()->CancelMatching();

		SureButton->SetIsEnabled(false);
		ReturnButton->SetIsEnabled(false);
	}
}

void UUI_WaitPeople::CountDown()
{
	bCountDown = true;
}

void UUI_WaitPeople::ResetWaitPeople()
{
	SureButton->SetIsEnabled(true);
	ReturnButton->SetIsEnabled(true);
}

void UUI_WaitPeople::InitPeople(const ETeamType &InTeamType, const TArray<FNetUserInfo> &UserInfo)
{
	CountDown();

	UHorizontalBox *BoxArray = NULL;
	if (InTeamType == ETeamType::TEAM_BLUE)
	{
		BlueTeam->ClearChildren();
		BoxArray = BlueTeam;
	}
	else if (InTeamType == ETeamType::TEAM_RED)
	{
		RedTeam->ClearChildren();
		BoxArray = RedTeam;
	}
	
	if (BoxArray)
	{
		if (IconClass)
		{
			for (auto &Tmp : UserInfo)
			{
				if (UUI_Icon *InIcon = CreateWidget<UUI_Icon>(GetWorld(), IconClass))
				{
					InIcon->InitUserInfo(Tmp);

					BoxArray->AddChildToHorizontalBox(InIcon);
				}
			}
		}
	}
}
