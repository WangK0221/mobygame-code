// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_TeamInfo.h"
#include "Components/VerticalBox.h"
#include "Team/UI_PlayersInfo.h"
#include "Components/VerticalBoxSlot.h"
#include "MobyGame/Data/MisData.h"
#include "ThreadManage.h"
#include "MobyGame/MobyGamePlayerState.h"
#include "MobyGame/MobyGamePlayerController.h"

void UUI_TeamInfo::NativeConstruct()
{
	Super::NativeConstruct();

	GetWorld()->GetFirstPlayerController()->InputComponent->BindAction(TEXT("TeamInfo"), IE_Pressed, this, &UUI_TeamInfo::OnClickedWidget);
	GetWorld()->GetFirstPlayerController()->InputComponent->BindAction(TEXT("TeamInfo"), IE_Released, this, &UUI_TeamInfo::OnReleasedClickedWidget);

	SetVisibility(ESlateVisibility::Hidden);

	if (AMobyGamePlayerController *InPlayerController = Cast<AMobyGamePlayerController>(GetWorld()->GetFirstPlayerController()))
	{
		InPlayerController->TeamInfoDelegate.BindUObject(this, &UUI_TeamInfo::BindDelegate);
	}
}

void UUI_TeamInfo::OnClickedWidget()
{
	SetVisibility(ESlateVisibility::HitTestInvisible);

	EnemyTeam->ClearChildren();
	FriendlyTeam->ClearChildren();

	//?????
	if (AMobyGamePlayerState* InGamePlayerState = GetPlayerState())
	{
		InGamePlayerState->RequestAllCharacterTeamsAttribute();
	}
}

void UUI_TeamInfo::OnReleasedClickedWidget()
{
	SetVisibility(ESlateVisibility::Hidden);
}

void UUI_TeamInfo::BindDelegate()
{
	if (AMobyGamePlayerState *InGamePlayerState = GetPlayerState())
	{
		//InGamePlayerState->GetPlayerData()->Team;
		InGamePlayerState->SimplePlayerTeamDelegate.BindLambda(
		[&](const TArray<FPlayerTeamNetPackage> & InPlayerTeamNetPackage)
		{		
			int32 i = 0;
			for (const auto& Tmp : InPlayerTeamNetPackage)
			{
				if (UUI_PlayersInfo* SlotWidget = CreateWidget<UUI_PlayersInfo>(GetWorld(), PlayersInfoClass))
				{
					UVerticalBoxSlot* GridSlot = NULL;
					if (i & 0x1)
					{
						GridSlot = EnemyTeam->AddChildToVerticalBox(SlotWidget);
					}
					else
					{
						GridSlot = FriendlyTeam->AddChildToVerticalBox(SlotWidget);
					}
					GridSlot->SetPadding(1.0f);
					GridSlot->SetHorizontalAlignment(EHorizontalAlignment::HAlign_Fill);
					GridSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Fill);

					SlotWidget->UpdateSlot(Tmp);

					//??ʼ????????
					if (Tmp.PlayerInfo.DeathTime != 0.f)
					{
						SlotWidget->Die(Tmp.PlayerInfo.DeathTime);
					}

					i++;
				}
			}		
		});
	}
	else
	{
		GThread::Get()->GetCoroutines().BindLambda(0.3f, [&]()
		{
			BindDelegate();
		});
	}
}
