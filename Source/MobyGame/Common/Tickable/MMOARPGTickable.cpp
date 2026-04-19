// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MMOARPGTickable.h"
#include "ThreadManage.h"

FMMOARPGTickable* FMMOARPGTickable::MMOARPGTickable = NULL;

FMMOARPGTickable* FMMOARPGTickable::Get()
{
	if (!MMOARPGTickable)
	{
		MMOARPGTickable = new FMMOARPGTickable();
	}

	return MMOARPGTickable;
}

void FMMOARPGTickable::Destroy()
{
	if (MMOARPGTickable)
	{
		delete MMOARPGTickable;
	}

	MMOARPGTickable = NULL;
}

void FMMOARPGTickable::Tick(float DeltaTime)
{
	GThread::Get()->Tick(DeltaTime);
}

TStatId FMMOARPGTickable::GetStatId() const
{
	return TStatId();
}
