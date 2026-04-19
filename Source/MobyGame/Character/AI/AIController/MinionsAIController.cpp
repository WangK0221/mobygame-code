// Copyright (C) RenZhai.2023.All Rights Reserved.


#include "MinionsAIController.h"
#include "Kismet/GameplayStatics.h"

#define MAX_TMP 99999999

//????Ϣ
struct FAITargetRef
{
	FAITargetRef()
		:InTarget(NULL)
		, RefCount(0)
		, Distance(0.f)
	{}

	AMobyGameCharacter* InTarget;
	int32 RefCount;
	float Distance;
};

//?????Ϣ
struct FAITargetRefs
{
	friend class AMinionsAIController;

	FAITargetRefs()
	{}

	void InitRef(const AMobyGameCharacter* InTarget);

	AMobyGameCharacter* GetTarget();
protected:
	int32 GetRefCountBase();
	bool InitTargetRef(TArray<FAITargetRef>& TargetRefs,const AMobyGameCharacter* InTarget);
	int32 GetBaseLineSingle(const TArray<FAITargetRef>& TargetRefs);
	void GetRefCountBaseRefTargets(int32 BaseLine, const TArray<FAITargetRef>& InRefs, TArray<const FAITargetRef*>& InTargetRefs);
	AMobyGameCharacter* GetRecentTargets(TArray<const FAITargetRef*>& InRefs);

private:
	TArray<FAITargetRef> Player;
	TArray<FAITargetRef> Tower;
	TArray<FAITargetRef> Minion;
	TArray<FAITargetRef> Monster;
};

void FAITargetRefs::GetRefCountBaseRefTargets(int32 BaseLine, const TArray<FAITargetRef>& InRefs, TArray<const FAITargetRef*>& InTargetRefs)
{
	for (auto &Tmp : InRefs)
	{
		if (Tmp.RefCount == BaseLine)
		{
			InTargetRefs.Add(&Tmp);
		}
	}
}

AMobyGameCharacter* FAITargetRefs::GetRecentTargets(TArray<const FAITargetRef*>& InRefs)
{
	AMobyGameCharacter* RecentTarget = NULL;
	float Distance = MAX_TMP;
	for (auto &Tmp : InRefs)
	{
		if (Tmp)
		{
			if (Tmp->Distance < Distance)
			{
				Distance = Tmp->Distance;
				RecentTarget = Tmp->InTarget;
			}
		}
	}

	return RecentTarget;
}

int32 FAITargetRefs::GetBaseLineSingle(const TArray<FAITargetRef>& TargetRefs)
{
	int32 CountBase = MAX_TMP;
	for (auto& Tmp : TargetRefs)
	{
		if (CountBase > Tmp.RefCount)
		{
			CountBase = Tmp.RefCount;
		}
	}

	return CountBase;
}

void FAITargetRefs::InitRef(const AMobyGameCharacter* InTarget)
{
	if (InitTargetRef(Minion, InTarget)){}
	else if (InitTargetRef(Tower, InTarget)) {}
	else if (InitTargetRef(Monster, InTarget)) {}
	else if (InitTargetRef(Player, InTarget)) {}
}

int32 FAITargetRefs::GetRefCountBase()
{
	TArray<int32> BaseLine;
	BaseLine.Add(GetBaseLineSingle(Minion));
	BaseLine.Add(GetBaseLineSingle(Monster));
	BaseLine.Add(GetBaseLineSingle(Tower));
	BaseLine.Add(GetBaseLineSingle(Player));

	int32 CountBase = MAX_TMP;
	for (auto &Tmp : BaseLine)
	{
		if (CountBase > Tmp)
		{
			CountBase = Tmp;
		}
	}

	return CountBase;
}

AMobyGameCharacter* FAITargetRefs::GetTarget()
{
	AMobyGameCharacter* Target = NULL;

	//I. ?????? - ?????Ĵ???
	const int32 CountBase = GetRefCountBase();
	if (CountBase != MAX_TMP)
	{
		//II. ?????? - ?????Ĵ???
		TArray<const FAITargetRef*> InMinion;
		GetRefCountBaseRefTargets(CountBase, Minion, InMinion);
		Target = GetRecentTargets(InMinion);
		if (Target)
		{
			return Target;
		}

		TArray<const FAITargetRef*> InMonster;
		GetRefCountBaseRefTargets(CountBase, Monster, InMonster);
		Target = GetRecentTargets(InMonster);
		if (Target)
		{
			return Target;
		}

		TArray<const FAITargetRef*> InTower;
		GetRefCountBaseRefTargets(CountBase, Tower, InTower);
		Target = GetRecentTargets(InTower);
		if (Target)
		{
			return Target;
		}

		TArray<const FAITargetRef*> InPlayer;
		GetRefCountBaseRefTargets(CountBase, Player, InPlayer);
		Target = GetRecentTargets(InPlayer);
		if (Target)
		{
			return Target;
		}
	}

	return Target;
}

bool FAITargetRefs::InitTargetRef(TArray<FAITargetRef>& TargetRefs, const AMobyGameCharacter* InTarget)
{
	for (auto &Tmp : TargetRefs)
	{
		if (Tmp.InTarget == InTarget)
		{
			Tmp.RefCount++;
			return true;
		}
	}

	return false;
}

AMinionsAIController::AMinionsAIController()
{
	//static ConstructorHelpers::FObjectFinder<UBehaviorTree> MinionsBehavior_Tree(TEXT("/Game/TopDownCPP/AI/Minions/MinionsBH"));
	//BTAsset = MinionsBehavior_Tree.Object;

	MissionTargetPtr = NULL;
}

void AMinionsAIController::BeginPlay()
{
	Super::BeginPlay();

	BTAsset = AIBTAsset;
}

void AMinionsAIController::InitContorller()
{
	Super::InitContorller();
}

bool AMinionsAIController::CheckRange()
{
	//??Χ??
	TArray<AActor*> OutActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AMobyGameCharacter::StaticClass(), OutActors);

	if (AMobyGameCharacter* InOwnerCharacter = Cast<AMobyGameCharacter>(GetPawn()))
	{
		for (auto& Tmp : OutActors)
		{
			if (Tmp != InOwnerCharacter)
			{
				if (AMobyGameCharacter* InCharacter = Cast<AMobyGameCharacter>(Tmp))
				{
					if (!InCharacter->IsDie())
					{
						//??鲻һ?
						if (InOwnerCharacter->GetTeam() != InCharacter->GetTeam())
						{
							float Distance = FVector::Dist(Tmp->GetActorLocation(), InOwnerCharacter->GetActorLocation());
							if (Distance <= 500.f)
							{
								return true;
							}
						}
					}
				}
			}
		}
	}

	return false;
}

AMobyGameCharacter* AMinionsAIController::FindTarget()
{
	AMobyGameCharacter* InTargetCharacter = NULL;

	//??Χ??
	TArray<AActor*> OutActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(),AMobyGameCharacter::StaticClass(),OutActors);

	//????????????
	FindMissionTarget(OutActors);

	FAITargetRefs Targets;
	if (AMobyGameCharacter* InOwnerCharacter = Cast<AMobyGameCharacter>(GetPawn()))
	{
		//I.?????Χ???????
		for (auto& Tmp : OutActors)
		{
			if (Tmp != InOwnerCharacter)
			{
				if (AMobyGameCharacter* InCharacter = Cast<AMobyGameCharacter>(Tmp))
				{
					if (!InCharacter->IsDie())
					{
						//??鲻һ?
						if (InOwnerCharacter->GetTeam() != InCharacter->GetTeam())
						{
							float Distance = FVector::Dist(Tmp->GetActorLocation(), InOwnerCharacter->GetActorLocation());
							if (Distance <= 500.f)
							{
								if (InCharacter->GetCharacterType() >= ECharacterType::REMOTE_MINION &&
									InCharacter->GetCharacterType() <= ECharacterType::SUPER_MINION)//??????
								{
									Targets.Minion.Add(FAITargetRef());
									Targets.Minion.Last().Distance = Distance;
									Targets.Minion.Last().InTarget = InCharacter;
								}
								else if (InCharacter->GetCharacterType() >= ECharacterType::FIRST_CLASS_TURRETS &&
									InCharacter->GetCharacterType() <= ECharacterType::BASE_TOWER)//????
								{
									Targets.Tower.Add(FAITargetRef());
									Targets.Tower.Last().Distance = Distance;
									Targets.Tower.Last().InTarget = InCharacter;
								}
								else if (InCharacter->GetCharacterType() == ECharacterType::PLAYER)//????
								{
									Targets.Player.Add(FAITargetRef());
									Targets.Player.Last().Distance = Distance;
									Targets.Player.Last().InTarget = InCharacter;
								}
								else if (InCharacter->GetCharacterType() >= ECharacterType::WILD_MONSTER)//????
								{
									Targets.Monster.Add(FAITargetRef());
									Targets.Monster.Last().Distance = Distance;
									Targets.Monster.Last().InTarget = InCharacter;
								}
							}
						}
					}
				}
			}
		}

		//II.???(ͬ??Ŀ???
		for (auto& Tmp : OutActors)
		{
			if (Tmp != InOwnerCharacter)
			{
				if (AMobyGameCharacter* InCharacter = Cast<AMobyGameCharacter>(Tmp))
				{
					if (!InCharacter->IsDie())
					{
						//ͬ??
						if (InOwnerCharacter->GetTeam() == InCharacter->GetTeam())
						{
							if (InCharacter->GetCharacterType() >= ECharacterType::REMOTE_MINION &&
								InCharacter->GetCharacterType() <= ECharacterType::SUPER_MINION)//??????
							{
								if (AMobyGameAIController* MinionsAIController = Cast<AMobyGameAIController>(InCharacter->GetController()))
								{
									Targets.InitRef(MinionsAIController->GetTarget());
								}
							}
						}
					}
				}
			}
		}
	}
	//????????????????Ŀ???????????ض??
	InTargetCharacter = Targets.GetTarget();

	if (!InTargetCharacter)
	{
		return GetMissionTarget(); //??Ŀ??
	}

	return InTargetCharacter;
}

void AMinionsAIController::FindMissionTarget(TArray<AActor*>& OutActors)
{
	if (!MissionTargetPtr.IsValid() || MissionTargetPtr->IsDie())
	{
		if (AMobyGameCharacter* InOwnerCharacter = Cast<AMobyGameCharacter>(GetPawn()))
		{
			float TmpDistance = 9999999.f;
			for (auto& Tmp : OutActors)
			{
				if (Tmp != InOwnerCharacter)
				{
					if (AMobyGameCharacter* InCharacter = Cast<AMobyGameCharacter>(Tmp))
					{
						if (!InCharacter->IsDie())
						{
							if (InCharacter->GetCharacterType() >= ECharacterType::FIRST_CLASS_TURRETS &&
								InCharacter->GetCharacterType() <= ECharacterType::MAIN_CRYSTAL_TOWER)//????
							{
								//??鲻һ?
								if (InOwnerCharacter->GetTeam() != InCharacter->GetTeam())
								{
									float Distance = FVector::Dist(Tmp->GetActorLocation(), InOwnerCharacter->GetActorLocation());
									if (Distance < TmpDistance)
									{
										TmpDistance = Distance;
										MissionTargetPtr = InCharacter;
									}
								}
							}
						}
					}
				}
			}
		}
	}
}

AMobyGameCharacter* AMinionsAIController::GetMissionTarget()
{
	return MissionTargetPtr.Get();
}
