//Copyright (C) RenZhai.2022.All Rights Reserved.
#include "PlayerControllerBase.h"
#include "SimplePopupUtils.h"
#include "Core/UI_SimplePopup.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/KismetSystemLibrary.h"
#include "HUDBase.h"
#include "Kismet/GameplayStatics.h"

APlayerControllerBase::APlayerControllerBase()
{
	static ConstructorHelpers::FClassFinder<UUI_SimplePopup> SimplePopup_BPClass(TEXT("/Game/SimplePopup_BP"));
	SimplePopupClass = SimplePopup_BPClass.Class;

	bShowMouseCursor = true;
}

void APlayerControllerBase::CreateWindows(const FText& InButtonName, const FText& InButtonContent, uint8 InProtocol)
{
	//if (!GetWorld()->IsNetMode(ENetMode::NM_DedicatedServer)) //在大厅 属于服务器和客户端的实体部分 不应该存在这个判定
	{
		if (SimplePopupClass)
		{
			SimplePopupUtils::CreatePopup(
				GetWorld(),
				SimplePopupClass,
				InButtonContent,
				ESimplePopupType::ONE,
				InButtonName,
				FText(),
				100.f,
				0.f,
				FSimpleDelegate::CreateUObject(this, &APlayerControllerBase::OnSureButtonClicked, InProtocol),
				FSimpleDelegate());
		}
	}
}

void APlayerControllerBase::OnSureButtonClicked(uint8 InProtocol)
{
	EWindowsMsgProtocol MsgType = (EWindowsMsgProtocol)InProtocol;
	switch (MsgType)
	{
		case EWindowsMsgProtocol::GAME_QUIT:
		{
			UKismetSystemLibrary::QuitGame(
				GetWorld(),
				this, 
				EQuitPreference::Type::Quit,
				false);
			break;
		}
		case EWindowsMsgProtocol::OPEN_HALL:
		{
			UGameplayStatics::OpenLevel(GetWorld(), TEXT("Hell_PlayerHallMap"));

			break;
		}
	}
}

// Called when the game starts or when spawned
void APlayerControllerBase::BeginPlay()
{
	Super::BeginPlay();

}

// Called every frame
void APlayerControllerBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	
}
