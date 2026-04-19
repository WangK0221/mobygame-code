// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobyGameMasterCharacter.h"

AMobyGameMasterCharacter::AMobyGameMasterCharacter()
{

}

void AMobyGameMasterCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

}

void AMobyGameMasterCharacter::InitCharacter()
{
	Super::InitCharacter();

	FActorSpawnParameters ActorSpawnParameters;
	ActorSpawnParameters.Instigator = Cast<APawn>(this);
	GetWorld()->SpawnActor<ABullet>(Bullet, GetFireLocation(), GetActorRotation(), ActorSpawnParameters);
}
