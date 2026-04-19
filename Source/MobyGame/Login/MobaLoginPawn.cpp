// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobaLoginPawn.h"

#if PLATFORM_WINDOWS
#pragma optimize("",off) 
#endif

AMobaLoginPawn::AMobaLoginPawn()
{

}
void AMobaLoginPawn::BeginPlay()
{
	Super::BeginPlay();

}

void AMobaLoginPawn::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

}

void AMobaLoginPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMobaLoginPawn::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

#if PLATFORM_WINDOWS
#pragma optimize("",on) 
#endif
