// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobyGameMinionsCharacter.h"
#include "ThreadManage.h"

AMobyGameMinionsCharacter::AMobyGameMinionsCharacter()
	:Super()
{
	WidgetTime = 0.f;
}

// Called when the game starts or when spawned
void AMobyGameMinionsCharacter::BeginPlay()
{
	Super::BeginPlay();

	//?????????Ѫ??????
	SetWidgetVisibility(false);
}

// Called every frame.
void AMobyGameMinionsCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (GetLocalRole() != ROLE_Authority)
	{
		if (WidgetTime > 0.f)
		{
			WidgetTime -= DeltaSeconds;
		}
		else
		{
			SetWidgetVisibility(false);
		}
	}
}

void AMobyGameMinionsCharacter::Hurt(bool bDie)
{
	if (GetLocalRole() != ROLE_Authority)
	{
		if (!bDie)
		{
			SetWidgetVisibility(true);
			WidgetTime = 80.f;
		}
		else
		{
			WidgetTime = 0.f;
		}
	}
}
