// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobyGameState.h"
#include "Net/UnrealNetwork.h"
#include "ThreadManage.h"
#include "Common/MethodUnit.h"
#include "Character/CharacterInstance/MobyGameCharacter.h"
#include "Character/CharacterInstance/MobyGameTurretsCharacter.h"
#include "MobyGameGameMode.h"

AMobyGameState::AMobyGameState()
{
	bGameOver = false;
	//SetReplicates(true);
	bRedSpawnSuper	= false;
	bBlueSpawnSuper	= false;
}

void AMobyGameState::RemoveCharacterData(int64 PlayerID)
{
	if (CharacterAttributes.Contains(PlayerID))
	{
		CharacterAttributes.Remove(PlayerID);
	}
}

void AMobyGameState::AddCharacterData(int64 PlayerID,int32 CharacterID)
{
	if (!CharacterAttributes.Contains(PlayerID))
	{
		CharacterAttributes.Add(PlayerID, *GetCharacterAttributeTemplate(CharacterID));
		CharacterAttributes[PlayerID].Reset();

		//ע???ǵ??? ??ӵȼ??
		int32 AddLevelID = CharacterAttributes[PlayerID].AddLevelID;
		if (AddLevelID != INDEX_NONE)
		{
			//?Ҫ???һ??layerState ,????
			if (AMobyGamePlayerState* InGamePlayerState = MethodUnit::GetPlayerState(GetWorld()))
			{
				if (const FSlotAttribute* InSlotAttribute = InGamePlayerState->GetSlotAttributeTemplate(AddLevelID))
				{
					CharacterAttributes[PlayerID].AddLevelValue = InSlotAttribute;
				}
			}
		}
	}
}

const TMap<int64, FCharacterAttribute>* AMobyGameState::GetCharacterAttributes()
{
	return &CharacterAttributes;
}

void AMobyGameState::ResponseCharacterAttribute(int32 InPlayerID, const ECharacterAttributeType Type, float InValue)
{
	if (InPlayerID != INDEX_NONE)
	{
		if (!CharacterAttributes.Contains(InPlayerID))
		{
			CharacterAttributes.Add(InPlayerID, FCharacterAttribute());
		}

		if (FCharacterAttribute* InCharacterAttribute = &CharacterAttributes[InPlayerID])
		{
			CharacterAttributes.Contains(InPlayerID);
			switch (Type)
			{
			case ECharacterAttributeType::ATTR_LV:
				InCharacterAttribute->Lv = (int32)InValue;
				break;
			case ECharacterAttributeType::ATTR_MANA:
				InCharacterAttribute->Mana = InValue;
				break;
			case ECharacterAttributeType::ATTR_MAX_MANA:
				InCharacterAttribute->MaxMana = InValue;
				break;
			case ECharacterAttributeType::ATTR_MAX_HEALTH:
				InCharacterAttribute->MaxHealth = InValue;
				break;
			case ECharacterAttributeType::ATTR_HEALTH:
				InCharacterAttribute->Health = InValue;
				break;
			case ECharacterAttributeType::ATTR_PHYSICAL_ATTACK:
				InCharacterAttribute->PhysicalAttack = InValue;
				break;
			case ECharacterAttributeType::ATTR_ARMOR:
				InCharacterAttribute->Armor = InValue;
				break;
			case ECharacterAttributeType::ATTR_MAGIC_ATTACK:
				InCharacterAttribute->MagicAttack = InValue;
				break;
			case ECharacterAttributeType::ATTR_MAGIC_DEFENSE:
				InCharacterAttribute->MagicDefense = InValue;
				break;
			case ECharacterAttributeType::ATTR_PHYSICAL_PENETRATION:
				InCharacterAttribute->PhysicalPenetration = InValue;
				break;
			case ECharacterAttributeType::ATTR_MAGIC_PENETRATION:
				InCharacterAttribute->MagicPenetration = InValue;
				break;
			case ECharacterAttributeType::ATTR_WALK_SPEED:
				InCharacterAttribute->WalkSpeed = InValue;
				break;
			case ECharacterAttributeType::ATTR_ATTACK_SPEED:
				InCharacterAttribute->AttackSpeed = InValue;
				break;
			case ECharacterAttributeType::ATTR_MAX_EXP:
				InCharacterAttribute->MaxEmpircalValue = InValue;
				break;
			case ECharacterAttributeType::ATTR_EXP:
				InCharacterAttribute->EmpircalValue = InValue;
				break;
			}

			SimpleUpdateAttributeDelegate.Broadcast(InPlayerID, Type);
		}
	}
}

void AMobyGameState::ResponseCharacterAttributes(int64 InPlayerID, const FCharacterAttribute& InAttr)
{
	//?????ǵ??
	if (CharacterAttributes.Contains(InPlayerID))
	{
		CharacterAttributes[InPlayerID] = InAttr;
	}
	else
	{
		CharacterAttributes.Add(InPlayerID,InAttr);
	}

	SimpleUpdateAttributesDelegate.Broadcast(InPlayerID);
}

void AMobyGameState::GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMobyGameState,PlayerLocation);
}

void AMobyGameState::UpdateCharacterAILocation(int64 InPlayerID, const FVector& InLocation)
{
	for (auto &Tmp : PlayerLocation)
	{
		if (Tmp.PlayerID == InPlayerID)
		{
			Tmp.Location = InLocation;
			break;
		}
	}
}

void AMobyGameState::AddCharacterAILocation(int64 InPlayerID, int32 InCharacterID,const FVector& InLocation)
{
	for (auto& Tmp : PlayerLocation)
	{
		if (Tmp.PlayerID == InPlayerID)
		{
			return;
		}
	}

	PlayerLocation.Add(FPlayerLocation());
	PlayerLocation[PlayerLocation.Num() - 1].CharacterID = InCharacterID;
	PlayerLocation[PlayerLocation.Num() - 1].PlayerID = InPlayerID;
	PlayerLocation[PlayerLocation.Num() - 1].Location = InLocation;
}

bool AMobyGameState::GetCharacterAILocation(int64 InPlayerID, FVector& InLocation)
{
	for (auto& Tmp : PlayerLocation)
	{
		if (Tmp.CharacterID == InPlayerID)
		{
			InLocation = Tmp.Location;
			return true;
		}
	}

	return false;
}

FCharacterAttribute* AMobyGameState::GetCharacterAttribute(int64 InPlayerID)
{
	for (auto& Tmp : CharacterAttributes)
	{
		if (Tmp.Key == InPlayerID)
		{
			return &Tmp.Value;
		}
	}

	return NULL;
}

int32 AMobyGameState::GetCharacterID(int64 InPlayerID)
{
	if (FCharacterAttribute* CA = GetCharacterAttribute(InPlayerID))
	{
		return CA->ID;
	}

	return INDEX_NONE;
}

const TArray<FPlayerLocation>& AMobyGameState::GetPlayerLocations()
{
	return PlayerLocation;
}

void AMobyGameState::RequestCharacterAttribute(int32 InPlayerID,int32 InUpdatePlayerID, const ECharacterAttributeType Type)
{
	if (InPlayerID != INDEX_NONE && InUpdatePlayerID != INDEX_NONE)
	{
		if (CharacterAttributes.Contains(InUpdatePlayerID))
		{
			const FCharacterAttribute& InCharacterAttribute = CharacterAttributes[InUpdatePlayerID];

			MethodUnit::ServerCallAllPlayerState<AMobyGamePlayerState>(GetWorld(), [&](AMobyGamePlayerState* InPlayerState)->MethodUnit::EServerCallType
			{
				if (InPlayerState->GetPlayerId() == InPlayerID)
				{
					//???Ż???
					FCharacterAttribute InAttr = InCharacterAttribute;
					InAttr.MaxMana = InCharacterAttribute.GetMaxMana();
					InAttr.MaxAnger = InCharacterAttribute.GetMaxAnger();
					InAttr.MaxHealth = InCharacterAttribute.GetMaxHealth();
					InAttr.PhysicalAttack = InCharacterAttribute.GetPhysicalAttack();
					InAttr.CriticalStrike = InCharacterAttribute.GetCriticalStrike();
					InAttr.Armor = InCharacterAttribute.GetArmor();
					InAttr.MagicAttack = InCharacterAttribute.GetMagicAttack();
					InAttr.MagicDefense = InCharacterAttribute.GetMagicDefense();
					InAttr.PhysicalPenetration = InCharacterAttribute.GetPhysicalPenetration();
					InAttr.MagicPenetration = InCharacterAttribute.GetMagicPenetration();
					InAttr.WalkSpeed = InCharacterAttribute.GetWalkSpeed();
					InAttr.AttackSpeed = InCharacterAttribute.GetAttackSpeed();

					switch (Type)
					{
					case ECharacterAttributeType::ATTR_NONE:
						InPlayerState->ResponseCharacterAttributes(InUpdatePlayerID, InAttr);
						break;
					case ECharacterAttributeType::ATTR_LV:
						InPlayerState->ResponseCharacterAttribute(InUpdatePlayerID, Type, (float)InAttr.Lv);
						break;
					case ECharacterAttributeType::ATTR_MANA:
						InPlayerState->ResponseCharacterAttribute(InUpdatePlayerID, Type, InAttr.Mana);
						break;
					case ECharacterAttributeType::ATTR_MAX_MANA:
						InPlayerState->ResponseCharacterAttribute(InUpdatePlayerID, Type, InAttr.GetMaxMana());
						break;
					case ECharacterAttributeType::ATTR_MAX_HEALTH:
						InPlayerState->ResponseCharacterAttribute(InUpdatePlayerID, Type, InAttr.GetMaxHealth());
						break;
					case ECharacterAttributeType::ATTR_HEALTH:
						InPlayerState->ResponseCharacterAttribute(InUpdatePlayerID, Type, InAttr.Health);
						break;
					case ECharacterAttributeType::ATTR_PHYSICAL_ATTACK:
						InPlayerState->ResponseCharacterAttribute(InUpdatePlayerID, Type, InAttr.PhysicalAttack);
						break;
					case ECharacterAttributeType::ATTR_ARMOR:
						InPlayerState->ResponseCharacterAttribute(InUpdatePlayerID, Type, InAttr.Armor);
						break;
					case ECharacterAttributeType::ATTR_MAGIC_ATTACK:
						InPlayerState->ResponseCharacterAttribute(InUpdatePlayerID, Type, InAttr.MagicAttack);
						break;
					case ECharacterAttributeType::ATTR_MAGIC_DEFENSE:
						InPlayerState->ResponseCharacterAttribute(InUpdatePlayerID, Type, InAttr.MagicDefense);
						break;
					case ECharacterAttributeType::ATTR_PHYSICAL_PENETRATION:
						InPlayerState->ResponseCharacterAttribute(InUpdatePlayerID, Type, InAttr.PhysicalPenetration);
						break;
					case ECharacterAttributeType::ATTR_MAGIC_PENETRATION:
						InPlayerState->ResponseCharacterAttribute(InUpdatePlayerID, Type, InAttr.MagicPenetration);
						break;
					case ECharacterAttributeType::ATTR_WALK_SPEED:
						InPlayerState->ResponseCharacterAttribute(InUpdatePlayerID, Type, InAttr.WalkSpeed);
						break;
					case ECharacterAttributeType::ATTR_ATTACK_SPEED:
						InPlayerState->ResponseCharacterAttribute(InUpdatePlayerID, Type, InAttr.AttackSpeed);
						break;
					case ECharacterAttributeType::ATTR_EXP:
						InPlayerState->ResponseCharacterAttribute(InUpdatePlayerID, Type, InAttr.EmpircalValue);
						break;
					case ECharacterAttributeType::ATTR_MAX_EXP:
						InPlayerState->ResponseCharacterAttribute(InUpdatePlayerID, Type, InAttr.MaxEmpircalValue);
						break;
					}

					return MethodUnit::EServerCallType::PROGRESS_COMPLETE;
				}

				return MethodUnit::EServerCallType::INPROGRESS;
			});	
		}
	}
}

void AMobyGameState::IterationTeamKillNumber(ETeamType Type)
{
	TeamKillInfo[Type]++;

	MethodUnit::ServerCallAllPlayerState<AMobyGamePlayerState>(GetWorld(), [&](AMobyGamePlayerState* InPlayerState)->MethodUnit::EServerCallType
	{
		int32 InFriendly = 0;
		int32 InEnemy = 0;
		if (InPlayerState->GetPlayerData()->Team == ETeamType::TEAM_RED)
		{
			InFriendly = TeamKillInfo[ETeamType::TEAM_RED];
			InEnemy = TeamKillInfo[ETeamType::TEAM_BLUE];
		}
		else if (InPlayerState->GetPlayerData()->Team == ETeamType::TEAM_BLUE)
		{
			InFriendly = TeamKillInfo[ETeamType::TEAM_BLUE];
			InEnemy = TeamKillInfo[ETeamType::TEAM_RED];
		}

		InPlayerState->ServerCallClientUpdateTeamKillInfo(InFriendly, InEnemy);
		
		return MethodUnit::EServerCallType::INPROGRESS;
	});
}

void AMobyGameState::BeginPlay()
{
	Super::BeginPlay();

	//if (GetWorld()->IsServer())
	if (GetLocalRole() == ENetRole::ROLE_Authority)
	{
		TeamKillInfo.Add(ETeamType::TEAM_RED,0);
		TeamKillInfo.Add(ETeamType::TEAM_BLUE,0);

		/// <KillSystem>
		/// ?㲥
		KillSystem.BloodFunction = [&](const int64& InKillerPlayer, const int64& InKilledPlayer)
		{
			AchievementKill(InKillerPlayer,EKillType::BLOOD);
		};
	
		KillSystem.AceFunction = [&](const int64& InKillerPlayer, const int64& InKilledPlayer)
		{
			bool bTeamDie = true;
			if (AMobyGamePlayerState* InKillPlayerState = MethodUnit::GetPlayerState(GetWorld(), InKillerPlayer))
			{
				//InKillPlayerState->GetPlayerData()->Team;

				MethodUnit::ServerCallAllCharacterAI<AMobyGameCharacter>(GetWorld(), [&](AMobyGameCharacter* InCharacter)->MethodUnit::EServerCallType
				{
					if (!InCharacter->IsDie())
					{
						bTeamDie = false;
					}

					return MethodUnit::EServerCallType::INPROGRESS;
				});

				if (bTeamDie)
				{
					GThread::Get()->GetCoroutines().BindLambda(3.f, [&]()
					{
						AchievementKill(InKillerPlayer, EKillType::ACE);
					});
				}
			}
		};
			
		KillSystem.KillFunction = [&](const int64& InKillerPlayer, const int64& InKilledPlayer)
		{
			Kill(InKillerPlayer, InKilledPlayer, EKillType::KILL);
		};

		KillSystem.DoubleKillsFunction = [&](const int64& InKillerPlayer, const int64& InKilledPlayer)
		{
			SerialKill(InKillerPlayer, InKilledPlayer, EKillType::DOUBLEKILLS);
		};

		KillSystem.TripleKillsFunction = [&](const int64& InKillerPlayer, const int64& InKilledPlayer)
		{
			SerialKill(InKillerPlayer, InKilledPlayer, EKillType::TRIPLEKILLS);
		};

		KillSystem.QuadraKillFunction = [&](const int64& InKillerPlayer, const int64& InKilledPlayer)
		{
			SerialKill(InKillerPlayer, InKilledPlayer, EKillType::QUADRAKILL);
		};

		KillSystem.PentaKillFunction = [&](const int64& InKillerPlayer, const int64& InKilledPlayer)
		{
			SerialKill(InKillerPlayer, InKilledPlayer, EKillType::PENTAKILL);
		};

		KillSystem.InvincibleFunction = [&](const int64& InKillerPlayer, const int64& InKilledPlayer)
		{
			AchievementKill(InKillerPlayer, EKillType::INVINCIBLE);
		};

		KillSystem.LegendaryFunction = [&](const int64& InKillerPlayer, const int64& InKilledPlayer)
		{
			AchievementKill(InKillerPlayer, EKillType::LEGENDARY);
		};
		/// </KillSystem>

		TArray<AActor*> SpawnPointArrays;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), ACharacterSpawnPoint::StaticClass(), SpawnPointArrays);
		
		TArray<ACharacterSpawnPoint*> CharacterSpawnPoints;
		for (auto& Tmp : SpawnPointArrays)
		{
			if (ACharacterSpawnPoint *InSpanwPoint = Cast<ACharacterSpawnPoint>(Tmp))
			{
				CharacterSpawnPoints.Add(InSpanwPoint);
			}
		}

		//??????????????
		MinionsSystem.Init(CharacterSpawnPoints);
		MinionsSystem.SetWorld(GetWorld());

		//??????????????
		MonsterSystem.Init(CharacterSpawnPoints);
		MonsterSystem.SetWorld(GetWorld());

		//??????????
		PlayerSystem.Init(CharacterSpawnPoints);
		PlayerSystem.SetWorld(GetWorld());

		//??????????
		TurretsSystem.Init(CharacterSpawnPoints);
		TurretsSystem.SetWorld(GetWorld());
	}
}

bool AMobyGameState::IsPlayer(const int64& InPlayerID)
{
	return MethodUnit::GetPlayerState(GetWorld(), InPlayerID) != NULL;
}

void AMobyGameState::SettlementDeath(const int64& InKillPlayerID, const int64& InKilledPlayerID)
{
	if (InKillPlayerID == InKilledPlayerID)
	{
		return ;
	}

	struct FExp
	{
		FExp()
			:KillTeam(ETeamType::TEAM_NEUTRAL)
			,KilledLocation(FVector::ZeroVector)
			,KillLocation(FVector::ZeroVector)
			,EmpircalReward(0.f)
		{}

		ETeamType KillTeam;
		FVector KilledLocation;
		FVector KillLocation;
		float EmpircalReward;
	};
	
	FExp Exp;
	TArray<AMobyGamePlayerCharacter*> MobyGamePlayerCharacters;
	auto GetRolesInScope = [&]()
	{
		for (TActorIterator<AMobyGamePlayerCharacter> It(GetWorld(), AMobyGamePlayerCharacter::StaticClass()); It; ++It)
		{
			AMobyGamePlayerCharacter* MobyGamePlayerCharacter = *It;
			float Distance = FVector::Dist(Exp.KilledLocation, MobyGamePlayerCharacter->GetActorLocation());
			if (Distance <= 1500.f)
			{
				if (MobyGamePlayerCharacter->GetTeam() == Exp.KillTeam)
				{
					MobyGamePlayerCharacters.Add(MobyGamePlayerCharacter);
				}
			}
		}
	};

	if (FCharacterAttribute* InKillCharacterAttribute = GetCharacterAttribute(InKillPlayerID))
	{
		if (const FCharacterAttribute* InKilledCharacterAttribute = GetCharacterAttribute(InKilledPlayerID))
		{
			Exp.EmpircalReward = InKilledCharacterAttribute->GetEmpircalReward();

			if (IsPlayer(InKillPlayerID)) //??????????
			{
				if (AMobyGamePlayerState* InKillPlayerState = MethodUnit::GetPlayerState(GetWorld(), InKillPlayerID))
				{
					//???????λ??Ͷ??
					if (AMobyPawn *InKillPawn = InKillPlayerState->GetPawn<AMobyPawn>())
					{
						Exp.KillLocation = InKillPawn->GetControllerCharacter()->GetActorLocation();	
						Exp.KillTeam = InKillPlayerState->GetPlayerData()->Team;
					}
				
					if (const FCharacterTable* InKillCharacterTable = MethodUnit::GetCharacterTableByPlayerID(GetWorld(), InKillPlayerID))
					{
						if (IsPlayer(InKilledPlayerID)) //????????????
						{
							InKillPlayerState->GetPlayerData()->Kill++;
							InKillPlayerState->UpdateKillInfo();

							//ͳ?Ʒ??
							IterationTeamKillNumber(InKillPlayerState->GetPlayerData()->Team);

							if (AMobyGamePlayerState* InKilledPlayerState = MethodUnit::GetPlayerState(GetWorld(), InKilledPlayerID))
							{
								//?????????λ?
								if (AMobyPawn* InKilledPawn = InKilledPlayerState->GetPawn<AMobyPawn>())
								{
									Exp.KilledLocation = InKilledPawn->GetControllerCharacter()->GetActorLocation();
								}

								InKilledPlayerState->GetPlayerData()->Killed++;
								InKilledPlayerState->UpdateKillInfo();

								//????
								for (const auto& Tmp : InKilledPlayerState->GetAssists())
								{
									if (AMobyGamePlayerState* InAssistsPlayerState = MethodUnit::GetPlayerState(GetWorld(), Tmp.PlayerID))
									{
										if (InAssistsPlayerState != InKillPlayerState)
										{
											InAssistsPlayerState->AddGold((int32)((float)InKilledCharacterAttribute->GetGoldReward() * 0.16f));

											InAssistsPlayerState->GetPlayerData()->Assists++;
											InAssistsPlayerState->UpdateKillInfo();
										}
									}
								}
							}

							//???????
							KillSystem.Kill(InKillPlayerID, InKilledPlayerID);
						}
						else
						{
							//
							if (const FCharacterTable* InKilledCharacterTable = MethodUnit::GetCharacterTableByPlayerID(GetWorld(), InKilledPlayerID))
							{
								if (AMobyGameCharacter* InGameCharacter = MethodUnit::GetGameCharacterForce(GetWorld(), InKilledPlayerID))
								{
									Exp.KilledLocation = InGameCharacter->GetActorLocation();

									//?????
									if (InKilledCharacterTable->CharacterType >= ECharacterType::FIRST_CLASS_TURRETS &&
										InKilledCharacterTable->CharacterType <= ECharacterType::BASE_TOWER)
									{
										//
										//InKillPlayerState->GetPlayerData()->Gold;

										//???????Ϣ
										FKillNetPackage NetPackage;
										NetPackage.KilledName = InKilledCharacterTable->CharacterName.ToString();
										NetPackage.KilledIcon = InKilledCharacterTable->CharacterIcon;
										NetPackage.KillerName = InKillPlayerState->GetPlayerName();
										NetPackage.KillerIcon = InKillCharacterTable->CharacterIcon;

										UpdateKillMsg(NetPackage);
									}
									else
									{
										InKillPlayerState->GetPlayerData()->KillDogFace++;
										InKillPlayerState->UpdateKillInfo();
									}
								}
							}
						}

						InKillPlayerState->AddGold(InKilledCharacterAttribute->GetGoldReward());
					}
				}
			}
			else
			{
				if (const FCharacterTable* InKillerCharacterTable = MethodUnit::GetCharacterTableByPlayerID(GetWorld(), InKillPlayerID))
				{
					if (AMobyGameCharacter* InGameCharacter = MethodUnit::GetGameCharacterForce(GetWorld(), InKillPlayerID))
					{
						Exp.KillLocation = InGameCharacter->GetActorLocation();
						Exp.KillTeam = InGameCharacter->GetTeam();
					}

					if (IsPlayer(InKilledPlayerID)) //???ɱ???
					{
						if (AMobyGamePlayerState* InKilledPlayerState = MethodUnit::GetPlayerState(GetWorld(), InKilledPlayerID))
						{
							//???????λ??Ͷ??
							if (AMobyPawn* InKilledPawn = InKilledPlayerState->GetPawn<AMobyPawn>())
							{
								Exp.KilledLocation = InKilledPawn->GetControllerCharacter()->GetActorLocation();
							}

							if (const FCharacterTable* InKilledCharacterTable = MethodUnit::GetCharacterTableByPlayerID(GetWorld(), InKilledPlayerID))
							{
								InKilledPlayerState->GetPlayerData()->Killed++;
								InKilledPlayerState->UpdateKillInfo();

								//???ҵ??Ҫ??????
								if (const FAssistPlayer* InMainAssistPlayer = InKilledPlayerState->GetLastAssist())
								{
									if (AMobyGamePlayerState* InMainAssistPlayerState = MethodUnit::GetPlayerState(GetWorld(), InMainAssistPlayer->PlayerID))
									{
										InMainAssistPlayerState->GetPlayerData()->Kill++;//?????????ҽ?????
										InMainAssistPlayerState->UpdateKillInfo();

										//ͳ?Ʒ??
										IterationTeamKillNumber(InMainAssistPlayerState->GetPlayerData()->Team);

										for (const auto& Tmp : InKilledPlayerState->GetAssists())
										{
											if (AMobyGamePlayerState* InAssistsPlayerState = MethodUnit::GetPlayerState(GetWorld(), Tmp.PlayerID))
											{
												if (InAssistsPlayerState != InMainAssistPlayerState)
												{
													InAssistsPlayerState->AddGold((int32)((float)InKilledCharacterAttribute->GetGoldReward() * 0.16f));
													InAssistsPlayerState->GetPlayerData()->Assists++;//?Բμ????????
													InAssistsPlayerState->UpdateKillInfo();
												}
											}
										}

										//???????
										KillSystem.Kill(InMainAssistPlayerState->GetPlayerId(), InKilledPlayerID);
									
										//?????
										InMainAssistPlayerState->AddGold(InKilledCharacterAttribute->GetGoldReward());
									}
								}
								else
								{
									//û???????? ??ұ?ɱ
									if (InKillerCharacterTable->CharacterType >= ECharacterType::FIRST_CLASS_TURRETS &&
										InKillerCharacterTable->CharacterType <= ECharacterType::BASE_TOWER)
									{
										//if (const FAssistPlayer* InMainAssistPlayer = InKilledPlayerState->GetLastAssist())
										//{

										//}

									}

									//???????Ϣ
									FKillNetPackage NetPackage;
									NetPackage.KilledName = InKilledPlayerState->GetPlayerName();
									NetPackage.KilledIcon = InKilledCharacterTable->CharacterIcon;
									NetPackage.KillerName = InKillerCharacterTable->CharacterName.ToString();
									NetPackage.KillerIcon = InKillerCharacterTable->CharacterIcon;

									UpdateKillMsg(NetPackage);
								}
							}
						}
					}
					else //???ɱ???
					{
						if (const FCharacterTable* InKilledCharacterTable = MethodUnit::GetCharacterTableByPlayerID(GetWorld(), InKilledPlayerID))
						{
							if (AMobyGameCharacter* InKilledGameCharacter = MethodUnit::GetGameCharacterForce(GetWorld(), InKilledPlayerID))
							{
								Exp.KilledLocation = InKilledGameCharacter->GetActorLocation();

								//?????
								if (InKilledCharacterTable->CharacterType >= ECharacterType::FIRST_CLASS_TURRETS &&
									InKilledCharacterTable->CharacterType <= ECharacterType::BASE_TOWER)
								{
									if (AMobyGameTurretsCharacter* InTurretsCharacter = Cast<AMobyGameTurretsCharacter>(InKilledGameCharacter))
									{
										if (const FAssistPlayer* InMainAssistPlayer = InTurretsCharacter->GetLastAssist())
										{
											if (AMobyGamePlayerState* InKillPlayerState = MethodUnit::GetPlayerState(GetWorld(), InMainAssistPlayer->PlayerID))
											{
												InKillPlayerState->AddGold(InKilledCharacterAttribute->GetGoldReward());
											}
										}
									}

									//???????Ϣ
									FKillNetPackage NetPackage;
									NetPackage.KilledName = InKilledCharacterTable->CharacterName.ToString();
									NetPackage.KilledIcon = InKilledCharacterTable->CharacterIcon;
									NetPackage.KillerName = InKillerCharacterTable->CharacterName.ToString();
									NetPackage.KillerIcon = InKillerCharacterTable->CharacterIcon;

									UpdateKillMsg(NetPackage);

									//?????
									if (!MobyGamePlayerCharacters.Num())
									{
										GetRolesInScope();
									}

									//??Χ??????????
									for (auto &Tmp : MobyGamePlayerCharacters)
									{										
										if (AMobyGamePlayerState* InPlayerStateInScope = MethodUnit::GetPlayerState(GetWorld(),Tmp->GetPlayerID()))
										{
											InPlayerStateInScope->AddGold(50);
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

	//?Ϊ??????
	if (Exp.EmpircalReward != 0.f)
	{
		if (!MobyGamePlayerCharacters.Num())
		{
			GetRolesInScope();
		}

		if (MobyGamePlayerCharacters.Num())
		{
			float EmpircalReward = Exp.EmpircalReward / (float)MobyGamePlayerCharacters.Num();
			for (auto* Tmp : MobyGamePlayerCharacters)
			{
				if (!Tmp->IsDie())
				{
					Tmp->AddExp(EmpircalReward);
				}
			}
		}
	}
}

void AMobyGameState::Death(const int64& InPlayerID)
{
	KillSystem.Death(InPlayerID);
}

void AMobyGameState::UpdateKillMsg(const FKillNetPackage& KillMsg)
{
	MethodUnit::ServerCallAllPlayerState<AMobyGamePlayerState>(GetWorld(), [&](AMobyGamePlayerState* InPlayerState)->MethodUnit::EServerCallType
	{
		InPlayerState->ServerCallClientUpdateKillMsg(KillMsg);

		return MethodUnit::EServerCallType::INPROGRESS;
	});
}

void AMobyGameState::Kill(const int64& InKillerPlayer, const int64& InKilledPlayer,EKillType InType)
{
	FKillNetPackage NetPackage;
	NetPackage.KillType = InType;
	if (const FCharacterTable* InCharacterKillerTable = MethodUnit::GetCharacterTableByPlayerID(GetWorld(), InKillerPlayer))
	{
		NetPackage.KillerIcon = InCharacterKillerTable->CharacterIcon;
	}

	if (const FCharacterTable* InCharacterKilledTable = MethodUnit::GetCharacterTableByPlayerID(GetWorld(), InKilledPlayer))
	{
		NetPackage.KilledIcon = InCharacterKilledTable->CharacterIcon;
	}

	if (AMobyGamePlayerState* InKillerGamePlayerState = MethodUnit::GetPlayerState(GetWorld(), InKillerPlayer))
	{
		NetPackage.KillerName = InKillerGamePlayerState->GetPlayerName();
	}

	if (AMobyGamePlayerState* InKilledGamePlayerState = MethodUnit::GetPlayerState(GetWorld(), InKilledPlayer))
	{
		NetPackage.KilledName = InKilledGamePlayerState->GetPlayerName();
	}

	MethodUnit::ServerCallAllPlayerState<AMobyGamePlayerState>(GetWorld(), [&](AMobyGamePlayerState* InPlayerState)->MethodUnit::EServerCallType
	{
		InPlayerState->ServerCallClientUpdateKillMsg(NetPackage);
		return MethodUnit::EServerCallType::INPROGRESS;
	});
}

void AMobyGameState::SerialKill(const int64& InKillerPlayer, const int64& InKilledPlayer,EKillType InType)
{
	FKillNetPackage NetPackage;
	NetPackage.KillType = InType;
	if (const FCharacterTable* InCharacterKillerTable = MethodUnit::GetCharacterTableByPlayerID(GetWorld(), InKillerPlayer))
	{
		NetPackage.KillerIcon = InCharacterKillerTable->CharacterIcon;
	}

	if (const FCharacterTable* InCharacterKilledTable = MethodUnit::GetCharacterTableByPlayerID(GetWorld(), InKilledPlayer))
	{
		NetPackage.KilledIcon = InCharacterKilledTable->CharacterIcon;
	}

	MethodUnit::ServerCallAllPlayerState<AMobyGamePlayerState>(GetWorld(), [&](AMobyGamePlayerState* InPlayerState)->MethodUnit::EServerCallType
	{
		InPlayerState->ServerCallClientUpdateKillMsg(NetPackage);
		return MethodUnit::EServerCallType::INPROGRESS;
	});
}

void AMobyGameState::AchievementKill(const int64& InKillerPlayer,EKillType InType)
{
	FKillNetPackage NetPackage;
	NetPackage.KillType = InType;
	if (const FCharacterTable *InCharacterTable = MethodUnit::GetCharacterTableByPlayerID(GetWorld(),InKillerPlayer))
	{
		NetPackage.KillerIcon = InCharacterTable->CharacterIcon;
	}

	MethodUnit::ServerCallAllPlayerState<AMobyGamePlayerState>(GetWorld(), [&](AMobyGamePlayerState* InPlayerState)->MethodUnit::EServerCallType
	{
		InPlayerState->ServerCallClientUpdateKillMsg(NetPackage);
		return MethodUnit::EServerCallType::INPROGRESS;
	});
}

void AMobyGameState::RemoveCharacterAILocation(int64 InPlayerID)
{
	FPlayerLocation PlayerLocation_Remove;
	for (auto &Tmp : PlayerLocation)
	{
		if (Tmp.PlayerID == InPlayerID)
		{
			PlayerLocation_Remove = Tmp;
		}
	}

	PlayerLocation.Remove(PlayerLocation_Remove);
}

void AMobyGameState::ServerCallClientAddBuff_Implementation(int64 InPlayerID, int32 InSlotID, float MaxCD)
{
	if (GetLocalRole() != ROLE_Authority)
	{
		UpdateBuffInfoDelegate.Broadcast(InPlayerID, InSlotID, MaxCD);
	}
}

void AMobyGameState::ServerCallClientEndBuff_Implementation(int64 InPlayerID, int32 InSlotID)
{
	if (GetLocalRole() != ROLE_Authority)
	{
		EndBuffInfoDelegate.Broadcast(InPlayerID, InSlotID);
	}
}

void AMobyGameState::NetMulticastCharacterAttribute_Implementation(APawn* InPawn, float InValue, const ECharacterAttributeType Type)
{
	if (GetLocalRole() != ROLE_Authority)
	{
		if (AMobyGameCharacter* InGameCharacter = Cast<AMobyGameCharacter>(InPawn))
		{
			switch (Type)
			{
			case ECharacterAttributeType::ATTR_NONE:
				break;
			case ECharacterAttributeType::ATTR_LV:
				InGameCharacter->SetNewLv(InValue);
				break;
			case ECharacterAttributeType::ATTR_MANA:
				InGameCharacter->SetNewMana(InValue);
				break;
			case ECharacterAttributeType::ATTR_MAX_MANA:
				break;
			case ECharacterAttributeType::ATTR_MAX_HEALTH:
				break;
			case ECharacterAttributeType::ATTR_HEALTH:
				InGameCharacter->SetNewHealth(InValue);
				break;
			case ECharacterAttributeType::ATTR_PHYSICAL_ATTACK:
				break;
			case ECharacterAttributeType::ATTR_ARMOR:
				break;
			case ECharacterAttributeType::ATTR_MAGIC_ATTACK:
				break;
			case ECharacterAttributeType::ATTR_MAGIC_DEFENSE:
				break;
			case ECharacterAttributeType::ATTR_PHYSICAL_PENETRATION:
				break;
			case ECharacterAttributeType::ATTR_MAGIC_PENETRATION:
				break;
			case ECharacterAttributeType::ATTR_WALK_SPEED:
				break;
			case ECharacterAttributeType::ATTR_ATTACK_SPEED:
				break;
			case ECharacterAttributeType::ATTR_MAX_EXP:
				break;
			case ECharacterAttributeType::ATTR_EXP:
				break;
			}
		}
	}
}

void AMobyGameState::GameOver(const ETeamType VictoryTeam)
{
	bGameOver = true;

	MethodUnit::ServerCallAllPlayerState<AMobyGamePlayerState>(
	GetWorld(), [&](AMobyGamePlayerState* InPlayerState)->MethodUnit::EServerCallType
	{
		if (VictoryTeam == InPlayerState->GetPlayerData()->Team) 
		{
			//?Ϸ?ɹ?
			InPlayerState->ServerCallClientGameOver(true);
		}
		else
		{ 
			//?Ϸʧ??
			InPlayerState->ServerCallClientGameOver(false);
		}

		return MethodUnit::EServerCallType::INPROGRESS;
	});

	//5s???????
	GThread::Get()->GetCoroutines().BindLambda(5.f,
	[&]()
	{
		if (AMobyGameGameMode *InGameMode = GetWorld()->GetAuthGameMode<AMobyGameGameMode>())
		{
			InGameMode->AllPlayerCheckOutRequests();
		}	
	});
}

void AMobyGameState::RemoveTurret(TWeakObjectPtr<AMobyGameArchitectureCharacter> InTurretsWeakPtr, const ETeamType InType)
{
	TurretsSystem.RemoveTurret(InTurretsWeakPtr, InType);
}

float AMobyGameState::GetRebornTime(const AMobyGameCharacter* InCharacter)
{
	return PlayerSystem.GetRebornTime(InCharacter);
}

void AMobyGameState::SetSpawnSuper(const ETeamType TeamType, bool bNewState)
{
	if (TeamType == ETeamType::TEAM_BLUE)
	{
		bBlueSpawnSuper = bNewState;
	}
	else if (TeamType == ETeamType::TEAM_RED)
	{
		bRedSpawnSuper = bNewState;
	}
}
