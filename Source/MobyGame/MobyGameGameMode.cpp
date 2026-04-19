// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobyGameGameMode.h"
#include "MobyGamePlayerController.h"
#include "UObject/ConstructorHelpers.h"
#include "MobyGameState.h"
#include "Character/CharacterInstance/MobyGameCharacter.h"
#include "MobyPawn.h"
#include "MobyGameHUD.h"
#include "MobyGamePlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "Character/Item/CharacterSpawnPoint.h"
#include "ThreadManage.h"
#include "Common/MethodUnit.h"
#include "MobaMacroType.h"
#include "Protocols/ServerProtocols.h"
#include "SimpleNetManage.h"

AMobyGameGameMode::AMobyGameGameMode()
{
	// Activate ticking in order to update the cursor every frame.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	// use our custom PlayerController class
	PlayerControllerClass = AMobyGamePlayerController::StaticClass();
	PlayerStateClass = AMobyGamePlayerState::StaticClass();
	HUDClass = AMobyGameHUD::StaticClass();
	// set default pawn class to our Blueprinted character

	GameStateClass = AMobyGameState::StaticClass();
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/TopDownCPP/Blueprints/MobyPlayer"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}

	RoomCountTime = 0.f;
}

// Called when the game starts or when spawned
void AMobyGameGameMode::BeginPlay()
{
	Super::BeginPlay();

	//通知网关服务器 DS服务器进入游戏地图
	DSEnterGameMap();
}

void AMobyGameGameMode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

}

// Called every frame
void AMobyGameGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//ʹ? ??? ?Ʒ װ?? buff
	MethodUnit::ServerCallAllPlayerState<AMobyGamePlayerState>(GetWorld(),
	[&](AMobyGamePlayerState* InPlayerState)->MethodUnit::EServerCallType
	{
		InPlayerState->TickData(DeltaTime);
		return MethodUnit::EServerCallType::INPROGRESS;
	});

	if (AMobyGameState *InGame = GetGameState<AMobyGameState>())
	{
		//?????ϵͳ
		InGame->KillSystem.Tick(DeltaTime);

		//С????
		InGame->MinionsSystem.Tick(DeltaTime);

		//?????
		InGame->MonsterSystem.Tick(DeltaTime);

		//?????
		InGame->PlayerSystem.Tick(DeltaTime);

		//?????
		InGame->TurretsSystem.Tick(DeltaTime);
	}

	//游戏倒计时  游戏自动关闭
	RoomCountTime += DeltaTime;
	if (RoomCountTime >= 2000.f)
	{
		RoomCountTime -= 30.f;

		QuitGame();
	}
}

void AMobyGameGameMode::Logout(AController* Exiting)
{
	Super::Logout(Exiting);

	if (Exiting)
	{
		int32 InPlayerNumber = GetNumPlayers();
		if (InPlayerNumber == 0)
		{
			QuitGame();
		}
	}
}

void AMobyGameGameMode::PlayerLogin(APlayerController* NewPlayer, int32 InPlayerID)
{
	if (AMobyGameState* InGame = GetGameState<AMobyGameState>())
	{
		if (AMobyGamePlayerState* InState = NewPlayer->GetPlayerState<AMobyGamePlayerState>())
		{
			if (UPlayerDataComponent* InData = InState->GetPlayerData())
			{
				if (InPlayerID != InState->GetPlayerId())
				{
					InState->SetPlayerId(InPlayerID);
				}

				InGame->KillSystem.AddKiller(InPlayerID);

				if (AMobyPawn* InPawn = NewPlayer->GetPawn<AMobyPawn>())
				{
					if (UMobyGameInstance* InGameInstance = GetWorld()->GetGameInstance<UMobyGameInstance>())
					{
						if (const FMobaTeamInfo* InTeamInfo = InGameInstance->FindMobaTeamInfoByPlayerID(InState->GetPlayerId()))
						{
							InState->SetPlayerName(InTeamInfo->UserInfo.UserName);

							InState->GetPlayerData()->Team = InTeamInfo->Team;

							InPawn->MobyGameCharacter = Cast<AMobyGamePlayerCharacter>(InGame->PlayerSystem.SpawnCharacter(
								InPawn,
								InState->GetPlayerId(),
								InTeamInfo->CharacterID,
								InState->GetPlayerData()->Team));

							if (InPawn->MobyGameCharacter)
							{	
								//????????
								InPawn->SetActorLocation(InPawn->MobyGameCharacter->GetActorLocation());

								//???ͷ??Ž??
								InPawn->ServerCallSetMobyGameCharacter(InPawn->MobyGameCharacter);
							}

							//???????? ???̵???
							InState->UpdateSpawnPointLocation();
						}
					}
				}
			}
		}
	}
}

void AMobyGameGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	
}

void AMobyGameGameMode::RecvProtocol(uint32 ProtocolNumber, FSimpleChannel* Channel)
{
	Super::RecvProtocol(ProtocolNumber, Channel);
}

void AMobyGameGameMode::LinkServerInfo(ESimpleNetErrorType InType, const FString& InMsg)
{
	Super::LinkServerInfo(InType, InMsg);
}

void AMobyGameGameMode::DSEnterGameMap()
{
	if (UMobyGameInstance* InGameInstance = GetGameInstance<UMobyGameInstance>())
	{
		FGuid InRoomID = InGameInstance->GetRoomID();
		SEND_DATA(SP_DSEnterGameMap, InRoomID);

		UE_LOG(LogTemp, Log, TEXT("[SP_DSEnterGameMap] Enter the game map."));
	}
}