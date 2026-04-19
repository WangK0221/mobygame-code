// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "RoomPawn.h"
#include "Components/SceneComponent.h"
#include "../MobyGameInstance.h"
#include "MobyGame/Room/RoomGameState.h"

// Sets default values
ARoomPawn::ARoomPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RoomRoot = CreateDefaultSubobject<USceneComponent>(TEXT("CameraBoom"));
	RootComponent = RoomRoot;
}

void ARoomPawn::RegistrationPlayer()
{
	if (UMobyGameInstance* InGameInstance = GetWorld()->GetGameInstance<UMobyGameInstance>())
	{
		//?ͻ???????????
		UserID = InGameInstance->GetUserInfo().UserID;

		RegistrationPlayerOnServer(InGameInstance->GetUserInfo());
	}
}

//?ʱ???ͻ??˴??????????????ԣ????ɷ?????????˴??????D?Ϊ?֤ ?ͻ?????????
void ARoomPawn::RegistrationPlayerOnServer_Implementation(const FNetUserInfo& InUserInfo)
{
	if (UMobyGameInstance* InGameInstance = GetWorld()->GetGameInstance<UMobyGameInstance>())
	{
		InGameInstance->AddUserToTeamInfo(InUserInfo);
	}

	//????????????
	UserID = InUserInfo.UserID;
}

// Called when the game starts or when spawned
void ARoomPawn::BeginPlay()
{
	Super::BeginPlay();

	if (GetLocalRole() == ENetRole::ROLE_AutonomousProxy)
	{
#if !WITH_EDITOR
		RegistrationPlayer();
#endif
	}
}

// Called every frame
void ARoomPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ARoomPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

