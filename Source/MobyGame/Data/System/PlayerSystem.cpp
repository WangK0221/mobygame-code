// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "PlayerSystem.h"
#include "../../Character/Item/CharacterSpawnPoint.h"
#include "../../Common/MethodUnit.h"
#include "../../Character/CharacterInstance/MobyGamePlayerCharacter.h"

FPlayerCharacterGroup::FPlayerCharacterGroup()
	:ChangeTimeType(EChangeTypeTime::STAGE_I)
{

}

FPlayerSystem::FPlayerSystem()
{

}

void FPlayerSystem::Tick(float DeltaSeconds)
{
	//???????
	CheckGroup(Blue, DeltaSeconds);
	CheckGroup(Red, DeltaSeconds);
}

AMobyGameCharacter* FPlayerSystem::SpawnCharacterInGroup(APawn* InPawn, FPlayerCharacterGroup& InGroup, int64 InPlayerID, int32 InCharacterID, ETeamType InTeam)
{
	for (auto& Tmp : InGroup.Characters)
	{
		if (Tmp.Character == NULL)
		{
			Tmp.Character = Spawn(InPawn,InPlayerID, InCharacterID, Tmp.SpawnPoint, InTeam);
			
			//?????
			if (AMobyGamePlayerCharacter *InPlayerCharacter = Cast<AMobyGamePlayerCharacter>(Tmp.Character))
			{
				InPlayerCharacter->DieDelegate.BindRaw(&Tmp, &FPlayerCharacter::ResetDeathTime);
			}

			return Tmp.Character.Get();
		}
	}

	return NULL;
}

void FPlayerSystem::CheckGroup(FPlayerCharacterGroup& InGroup, float DeltaSeconds)
{
	//?Ϸʱ??ǲ??????????ƽ׶?
	if (GetWorld()->GetRealTimeSeconds() >= 60.f * 0.3f)
	{
		if (InGroup.ChangeTimeType == EChangeTypeTime::STAGE_I)
		{
			ChangeTime(InGroup, 5.f);
			InGroup.ChangeTimeType = EChangeTypeTime::STAGE_II;
		}
	}
	else if (GetWorld()->GetRealTimeSeconds() >= 60.f * 18.f)
	{
		if (InGroup.ChangeTimeType == EChangeTypeTime::STAGE_II)
		{
			ChangeTime(InGroup, 10.f);
			InGroup.ChangeTimeType = EChangeTypeTime::STAGE_III;
		}		
	}
	else if (GetWorld()->GetRealTimeSeconds() >= 60.f * 30.f)
	{
		if (InGroup.ChangeTimeType == EChangeTypeTime::STAGE_III)
		{
			ChangeTime(InGroup, 15.f);
			InGroup.ChangeTimeType = EChangeTypeTime::STAGE_IV;
		}
	}
	else if (GetWorld()->GetRealTimeSeconds() >= 60.f * 40.f)
	{
		if (InGroup.ChangeTimeType == EChangeTypeTime::STAGE_IV)
		{
			ChangeTime(InGroup, 20.f);
			InGroup.ChangeTimeType = EChangeTypeTime::STAGE_V;
		}
	}

	//???????? 
	for (auto& Tmp : InGroup.Characters)
	{
		if (Tmp.Character != NULL)
		{
			if (Tmp.Character->IsDie())
			{
				Tmp.Time -= DeltaSeconds;
				if (Tmp.Time <= 0.f)
				{
					Tmp.Character->MultCastReborn();
					Tmp.ResetDeathTime();
				}
			}
		}
	}
}

void FPlayerSystem::ChangeTime(FPlayerCharacterGroup& InGroup,float InNewTime)
{
	for (auto &Tmp : InGroup.Characters)
	{
		Tmp.MaxTime += (Tmp.MaxTime + InNewTime);
	}
}

float FPlayerSystem::GetRebornTime(const AMobyGameCharacter* InCharacter)
{
	auto GetTime = [&](FPlayerCharacterGroup InGroup)->float
	{
		for (auto& Tmp : InGroup.Characters)
		{
			if (Tmp.Character == InCharacter)
			{
				return Tmp.Time;
			}
		}

		return INDEX_NONE;
	};

	float NewTime = GetTime(Red);
	if (NewTime == INDEX_NONE)
	{
		NewTime = GetTime(Blue);
	}

	return NewTime;
}

AMobyGameCharacter* FPlayerSystem::SpawnCharacter(APawn *InPawn,int64 InPlayerID, int32 InCharacterID, ETeamType Type)
{
	if (Type == ETeamType::TEAM_BLUE)
	{
		return SpawnCharacterInGroup(InPawn,Blue, InPlayerID, InCharacterID, Type);
	}
	else if (Type == ETeamType::TEAM_RED)
	{
		return SpawnCharacterInGroup(InPawn,Red, InPlayerID, InCharacterID, Type);
	}

	return NULL;
}

void FPlayerSystem::Init(const TArray<ACharacterSpawnPoint*>& InGameCharacters)
{
	auto InitPlayerPoint = [](FPlayerCharacterGroup& InGroup, const FVector& NewLocation)
	{
		InGroup.Characters.Add(FPlayerCharacter());
		FPlayerCharacter& InCharacter = InGroup.Characters.Last();
		InCharacter.SpawnPoint = NewLocation;
	};

	for (auto& Tmp : InGameCharacters)
	{
		if (Tmp->GetCharacterType() == ECharacterType::PLAYER)
		{
			if (Tmp->GetType() == ETeamType::TEAM_RED)
			{
				InitPlayerPoint(Red, Tmp->GetActorLocation());
			}
			else if (Tmp->GetType() == ETeamType::TEAM_BLUE)
			{
				InitPlayerPoint(Blue, Tmp->GetActorLocation());
			}
		}
	}
}

FPlayerCharacter::FPlayerCharacter()
	:SpawnPoint(FVector::ZeroVector)
	, Character(NULL)
	, Time(11.f)
	, MaxTime(11.f)
{

}

void FPlayerCharacter::ResetDeathTime()
{
	Time = MaxTime;
}
