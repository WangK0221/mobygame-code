// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobyGamePlayerState.h"
#include "PlayerComponent/PlayerDataComponent.h"
#include "Table/SlotTable.h"
#include "Common/MethodUnit.h"
#include "MobyPawn.h"
#include "Character/Item/CharacterSpawnPoint.h"
#include "Kismet/GameplayStatics.h"
#include "ThreadManage.h"
#include "Common/NumericalCalculationUnit.h"
#include "Character/CharacterInstance/MobyGameCharacter.h"
#include "MobyGame/MobyGameInstance.h"
#include "MobyGame/Common/MethodUnit.h"

AMobyGamePlayerState::AMobyGamePlayerState()
{
	//// Activate ticking in order to update the cursor every frame.
	//PrimaryActorTick.bCanEverTick = true;
	//PrimaryActorTick.bStartWithTickEnabled = true;

	static ConstructorHelpers::FObjectFinder<UDataTable> Slot_Table(TEXT("/Game/Table/SlotTable"));
	SlotTablePtr = Slot_Table.Object;

	static ConstructorHelpers::FObjectFinder<UDataTable> Slot_Attribute(TEXT("/Game/Table/SlotAttribute"));
	SlotAttributePtr = Slot_Attribute.Object;

	PlayerData = CreateDefaultSubobject<UPlayerDataComponent>(TEXT("Data"));
	//RootComponent = PlayerData;

	GoldTime = 0.f;
	BuffTime = 0.f;
	RecoveryTime = 0.f;
	ShopLocation = FVector::ZeroVector;
	BloodLocation = FVector::ZeroVector;

	bLockSkill = false;
}

void AMobyGamePlayerState::BeginPlay()
{
	Super::BeginPlay();

}

//ģ?playerState????????
void AMobyGamePlayerState::ClientInitialize(class AController* C)
{
	Super::ClientInitialize(C);

	//???еĿͻ??˴??
	if (AMobyGamePlayerController *InPlayerController = Cast<AMobyGamePlayerController>(C))
	{
		InPlayerController->InitBindDelegate();
	}

	//?????͸?¿ͻ?????
	UpdateClientByServer();
}

void AMobyGamePlayerState::UpdateClientTeamByServer_Implementation(ETeamType InTeam)
{
	if (PlayerData)
	{
		PlayerData->Team = InTeam;

		//??³??????MovbaGameCharacterTeamColor
		MethodUnit::ServerCallAllCharacter<AMobyGameCharacter>(GetWorld(),
		[&](AMobyGameCharacter *InCharacter)->MethodUnit::EServerCallType
		{
			InCharacter->UpdateTeamColorAndHealth();

			return MethodUnit::EServerCallType::INPROGRESS;
		});
	}
}

void AMobyGamePlayerState::UpdateClientByServer_Implementation()
{
	UpdateClient();

	UpdateClientTeamByServer(PlayerData->Team);
}

const FSlotTable* AMobyGamePlayerState::GetSlotTableTemplate(int32 InID)
{
	for (auto &Tmp : *GetSlotTablesTemplate())
	{
		if (Tmp->ID == InID)
		{
			return Tmp;
		}
	}

	return NULL;
}

const FSlotAttribute* AMobyGamePlayerState::GetSlotAttributeTemplate(int32 InID)
{
	for (auto& Tmp : *GetSlotAttributesTemplate())
	{
		if (Tmp->ID == InID)
		{
			return Tmp;
		}
	}

	return NULL;
}

const TArray<FSlotTable*>* AMobyGamePlayerState::GetSlotTablesTemplate()
{
	if (!CacheSlotTables.Num())
	{
		if (SlotTablePtr)
		{
			SlotTablePtr->GetAllRows(TEXT("Slot Tables"), CacheSlotTables);
		}
		else
		{

		}
	}

	return &CacheSlotTables;
}

const TArray<FSlotAttribute*>* AMobyGamePlayerState::GetSlotAttributesTemplate()
{
	if (!CacheSlotAttribute.Num())
	{
		if (SlotAttributePtr)
		{
			SlotAttributePtr->GetAllRows(TEXT("Slot Attribute"), CacheSlotAttribute);
		}
		else
		{

		}
	}

	return &CacheSlotAttribute;
}

FSlotAttribute* AMobyGamePlayerState::GetSlotAttributeBySkillID(int32 InSkillID)
{
	for (auto &Tmp : PlayerData->SlotAttributes->Attributes)
	{
		if (Tmp.Value.ID == InSkillID)
		{
			return &Tmp.Value;
		}
	}

	return NULL;
}

FSlotAttribute* AMobyGamePlayerState::GetSlotAttribute(int32 InSlotID)
{
	if (PlayerData->SlotAttributes->Contains(InSlotID))
	{
		return (*PlayerData->SlotAttributes)[InSlotID];
	}

	return NULL;
}

bool AMobyGamePlayerState::IsCDValid(int32 InID)
{
	if (FSlotData *InSlotData = GetSlotData(InID))
	{
		return InSlotData->CD <= 0.f;
	}

	return false;
}

bool AMobyGamePlayerState::AddSlotAttributes(int32 InKey, int32 InSlotID)
{
	if (const FSlotAttribute *InSlotAttribute = GetSlotAttributeTemplate(InSlotID))
	{
		return AddSlotAttributes(InKey, InSlotAttribute);
	}

	return false;
}

void AMobyGamePlayerState::CallClientAddBuff(const FSlotAttribute* InBuffAttribute)
{
	if (InBuffAttribute)
	{
		if (InBuffAttribute->Type == ESlotAttributeType::SLOTATTRIBUTETYPE_CONTINUED)
		{
			if (AMobyGameState* InGameState = GetWorld()->GetGameState<AMobyGameState>())
			{
				InGameState->ServerCallClientAddBuff(GetPlayerId(), InBuffAttribute->ID, InBuffAttribute->CD.Value);//???
			}
		}
	}
}

bool AMobyGamePlayerState::AddSlotAttributes(int32 InKey, const FSlotAttribute* InSlotData)
{
	if (InSlotData)
	{
		if (PlayerData->SlotAttributes->Contains(InKey))
		{
			*(*PlayerData->SlotAttributes.Get())[InKey] = *InSlotData;
		}
		else
		{
			PlayerData->SlotAttributes->Add(InKey, *InSlotData);
		}

		//???ȥ???uff
		CallClientAddBuff(InSlotData);

		//ע???????????
		if (InSlotData->AddLevelID != INDEX_NONE)
		{
			if (const FSlotAttribute* InSlotAttributeAddLevel = GetSlotAttributeTemplate(InSlotData->AddLevelID))
			{
				(*PlayerData->SlotAttributes)[InKey]->AddLevelValue = InSlotAttributeAddLevel;
			}
		}

		//ע????buf????
		if (InSlotData->BuffID != INDEX_NONE)
		{
			if (const FSlotAttribute* InSlotAttributeBuff = GetSlotAttributeTemplate(InSlotData->BuffID))
			{
				(*PlayerData->SlotAttributes)[InKey]->Buff = InSlotAttributeBuff;
			}
		}

		//ע????Skill????
		if (InSlotData->SkillID != INDEX_NONE)
		{
			if (const FSlotAttribute* InSlotAttributeSkill = GetSlotAttributeTemplate(InSlotData->SkillID))
			{
				(*PlayerData->SlotAttributes)[InKey]->AddLevelValue = InSlotAttributeSkill;
			}
		}

		return true;
	}
	
	return false;
}

bool AMobyGamePlayerState::RecursionAddSlotAttributes(int32 InSlotID)
{
	if (const FSlotAttribute* InSlotAttribute = GetSlotAttributeTemplate(InSlotID))
	{
		int32 RandID = FMath::RandRange(0, 9999999);
		if (!PlayerData->SlotAttributes->Contains(RandID))
		{
			PlayerData->SlotAttributes->Add(RandID,*InSlotAttribute);
			return true;
		}

		return RecursionAddSlotAttributes(InSlotID);
	}

	return false;
}

bool AMobyGamePlayerState::IsExistInInventory(int32 InItemID)
{
	for (auto& Tmp : PlayerData->InventorySlots)
	{
		if (Tmp.Value.SlotID == InItemID)
		{
			if (Tmp.Value.Number < 5)
			{
				return true;
			}
		}
	}

	return false;
}

bool AMobyGamePlayerState::AddSlotToInventory(int32 InSlotID)
{
	if (const FSlotTable *InSlotTable = GetSlotTableTemplate(InSlotID))
	{
		bool bExist = IsExistInInventory(InSlotID);
		bool bConsumables = InSlotTable->SlotType.Contains(ESlotType::SLOT_CONSUMABLES);

		auto AddSlot = [&]()->int32
		{
			for (auto& Tmp : PlayerData->InventorySlots)
			{
				if (Tmp.Value.SlotID == INDEX_NONE)
				{
					if (bConsumables && !bExist)
					{
						Tmp.Value.Number = 1;
					}
					Tmp.Value.SlotID = InSlotTable->ID;
					Tmp.Value.SlotICO = InSlotTable->SlotIcon;

					return Tmp.Key;
				}
			}

			return INDEX_NONE;
		};

		int32 InInventoryID = INDEX_NONE;
		if (bConsumables)
		{
			if (bExist)
			{
				for (auto& Tmp : PlayerData->InventorySlots)
				{
					if (InSlotTable->ID == Tmp.Value.SlotID && Tmp.Value.SlotID != INDEX_NONE)
					{
						if (Tmp.Value.Number < 5)
						{
							Tmp.Value.Number++;

							//֪ͨ???????˸???lot
							ServerCallClientUpdateSlot(Tmp.Key, Tmp.Value);

							return true;
						}
					}
				}
			}
			else
			{
				InInventoryID = AddSlot();
			}
		}
		else
		{
			InInventoryID = AddSlot();
		}

		if (InInventoryID != INDEX_NONE)
		{
			bool bAttributes = true;
			if (!IsSlotAttributesContinued(InSlotID))
			{
				bAttributes = AddSlotAttributes(InInventoryID, InSlotID);
				
				//?Ǽ???????
				if (!IsSlotAttributesSkill(InSlotID))
				{
					if (AMobyGameState* InState = GetWorld()->GetGameState<AMobyGameState>())
					{
						//??´?????????
						InState->RequestCharacterAttribute(
							GetPlayerId(),
							GetPlayerId(),
							ECharacterAttributeType::ATTR_NONE);
					}
				}
			}

			//֪ͨ???????˸???lot
			if (bAttributes)
			{
				ServerCallClientUpdateSlot(InInventoryID, PlayerData->InventorySlots[InInventoryID]);
			}
			
			return true;
		}
	}
	
	return false;
}

bool AMobyGamePlayerState::IsSlotAttributesContinued(int32 InSlotID)
{
	if (const FSlotAttribute* InSlotAttribute = GetSlotAttributeTemplate(InSlotID))
	{
		return InSlotAttribute->Type == ESlotAttributeType::SLOTATTRIBUTETYPE_CONTINUED;
	}

	return false;
}

bool AMobyGamePlayerState::IsInventorySlotValid()
{
	for (auto &Tmp :PlayerData->InventorySlots)
	{
		if (Tmp.Value.SlotID == INDEX_NONE)
		{
			return true;
		}
	}

	return false;
}

bool AMobyGamePlayerState::IsInventorySlotValid(int32 InInventoryID)
{
	for (auto& Tmp : PlayerData->InventorySlots)
	{
		if (Tmp.Key == InInventoryID)
		{
			return Tmp.Value.SlotID != INDEX_NONE;
		}
	}

	return false;
}

FSlotData* AMobyGamePlayerState::GetInventorySlotData(int32 InInvetoryID)
{
	if (PlayerData)
	{
		if (PlayerData->InventorySlots.Contains(InInvetoryID))
		{
			return &PlayerData->InventorySlots[InInvetoryID];
		}
	}

	return NULL;
}

TMap<int32, FSlotData>* AMobyGamePlayerState::GetInventorySlotData()
{
	return &PlayerData->InventorySlots;
}

void AMobyGamePlayerState::GetSkillAllKeys(TArray<int32>& InKeys)
{
	GetAllSlotKeys(PlayerData->SkillSlots, InKeys);
}

void AMobyGamePlayerState::GetInventoryAllKeys(TArray<int32>& InKeys)
{
	GetAllSlotKeys(PlayerData->InventorySlots, InKeys);
}

void AMobyGamePlayerState::CheckInventory(int32 InInvetoryID)
{
	if (FSlotData *InSlotData = GetInventorySlotData(InInvetoryID))
	{
		if (InSlotData->Number == 0)
		{
			InSlotData->Reset();

			PlayerData->SlotAttributes->Remove(InInvetoryID);
		}
	}
}

void AMobyGamePlayerState::GetInventorySlotNetPackage(FSlotDataNetPackage& InNetPackage)
{
	for (auto &Tmp :PlayerData->InventorySlots)
	{
		InNetPackage.SlotIDs.Add(Tmp.Key);
		InNetPackage.Slots.Add(Tmp.Value);
	}
}

void AMobyGamePlayerState::GetSkillSlotNetPackage(FSlotDataNetPackage& InNetPackage)
{
	for (auto& Tmp : PlayerData->SkillSlots)
	{
		InNetPackage.SlotIDs.Add(Tmp.Key);
		InNetPackage.Slots.Add(Tmp.Value);
	}
}

void AMobyGamePlayerState::RecursionCreateInventorySlot()
{
	RecursionCreateSlot(PlayerData->InventorySlots, PlayerData->SkillSlots);
}

void AMobyGamePlayerState::GetAllSlotKeys(const TMap<int32, FSlotData>& InData, TArray<int32>& InIDs)
{
	for (auto &Tmp : InData)
	{
		InIDs.Add(Tmp.Key);
	}
}

void AMobyGamePlayerState::ServerCallClientInitSkill_Implementation(const FSlotDataNetPackage& InSkillySlots)
{
	PlayerData->SkillSlots.Empty();
	for (int32 i = 0; i < InSkillySlots.SlotIDs.Num(); i++)
	{
		PlayerData->SkillSlots.Add(InSkillySlots.SlotIDs[i], InSkillySlots.Slots[i]);
	}

	InitSlotsDelegate.Broadcast(InSkillySlots.SlotIDs);
}

//?????ϲ??
void AMobyGamePlayerState::ClientCallServerUpdateInventory_Implementation(int32 InMoveInventoryID, int32 InMovedInventoryID)
{
	if (PlayerData->InventorySlots.Contains(InMoveInventoryID) && 
		PlayerData->InventorySlots.Contains(InMovedInventoryID))
	{
		FSlotData& InventorySlotA = PlayerData->InventorySlots[InMoveInventoryID];
		FSlotData& InventorySlotB = PlayerData->InventorySlots[InMovedInventoryID];
		if (InventorySlotB.SlotID == INDEX_NONE) //???
		{
			//??????
			InventorySlotB = InventorySlotA;
			InventorySlotA.Reset();

			//???ƶ? ??D???
			if (PlayerData->SkillSlotQueue.Contains(InMoveInventoryID))
			{
				PlayerData->SkillSlotQueue.Remove(InMoveInventoryID);
				PlayerData->SkillSlotQueue.Add(InMovedInventoryID,&InventorySlotB);
			}

			//?????
			PlayerData->SlotAttributes->SetKeyToNewKey(InMoveInventoryID, InMovedInventoryID);
		}
		else //????
		{
			//???????
			FSlotData InventoryTmpSlot = InventorySlotA;
			InventorySlotA = InventorySlotB;
			InventorySlotB = InventoryTmpSlot;

			//CD ??н???
			{
				if (PlayerData->SkillSlotQueue.Contains(InMoveInventoryID))
				{
					PlayerData->SkillSlotQueue.Remove(InMoveInventoryID);
					PlayerData->SkillSlotQueue.Add(InMoveInventoryID, &InventorySlotA);
				}

				if (PlayerData->SkillSlotQueue.Contains(InMovedInventoryID))
				{
					PlayerData->SkillSlotQueue.Remove(InMovedInventoryID);
					PlayerData->SkillSlotQueue.Add(InMovedInventoryID, &InventorySlotB);
				}
			}

			//??????
			PlayerData->SlotAttributes->SwapKeyAKeyB(InMoveInventoryID, InMovedInventoryID);
		}

		//֪ͨ???????????I
		ServerCallClientUpdateSlot(InMoveInventoryID, InventorySlotA);
		ServerCallClientUpdateSlot(InMovedInventoryID, InventorySlotB);
	}
}

void AMobyGamePlayerState::Use_Implementation(int32 InUIID)
{
	FSlotData* InSlotData = GetInventorySlotData(InUIID);
	if (!InSlotData)
	{
		InSlotData = GetSkillSlotData(InUIID);
		if (InSlotData)//???
		{
			if (!bLockSkill) //????
			{
				if (FSlotAttribute* InSkillAttribute = GetSlotAttribute(InUIID))
				{
					if (!UseMana(InSkillAttribute))
					{
						return;
					}
				}
			}
			else
			{
				return;
			}
		}
	}

	if (InSlotData)
	{
		if (InSlotData->Number != INDEX_NONE)
		{
			if (InSlotData->Number > 0)
			{
				InSlotData->Number--;
				ServerCallClientUpdateSlot(InUIID, *InSlotData);
			}
		}

		//buff
		if (IsSlotAttributesContinued(InSlotData->SlotID))
		{
			AddSlotAttributes(InUIID, InSlotData->SlotID);
		}

		if (FSlotAttribute *InAttribute = GetSlotAttribute(InUIID))
		{
			if (InAttribute->Type != ESlotAttributeType::SLOTATTRIBUTETYPE_PERMANENT)
			{
				if (InAttribute->Type == ESlotAttributeType::SLOTATTRIBUTETYPE_CONTINUED)
				{
					BuffSlotQueue.Add(InUIID, *InAttribute);			//buff ???
				}
				else
				{
					InSlotData->CD = InAttribute->CD.Value;
					PlayerData->SkillSlotQueue.Add(InUIID, InSlotData);//???
				}

				ServerCallClientStartUpdateCD(InUIID, *InSlotData);

				//ִ????
				int32 InSkillID = GetSkillID(InUIID);
				if (InSkillID != INDEX_NONE)
				{
					if (AMobyPawn* MobyPawn = GetPawn<AMobyPawn>())
					{
						//????????????
						if (AMobyGamePlayerCharacter* InCharacter = Cast<AMobyGamePlayerCharacter>(MobyPawn->GetControllerCharacter()))
						{
							InCharacter->bPressSkillKey = true;
						}

						MobyPawn->SkillAttack(InSkillID);
					}
				}
			}
		}
	}
}

void AMobyGamePlayerState::ServerCallClientInitInventory_Implementation(const FSlotDataNetPackage& InInventorySlots)
{
	for (int32 i = 0; i < InInventorySlots.SlotIDs.Num(); i++)
	{
		if (PlayerData->InventorySlots.Contains(InInventorySlots.SlotIDs[i]))
		{
			PlayerData->InventorySlots[InInventorySlots.SlotIDs[i]] = InInventorySlots.Slots[i];
		}
		else
		{
			PlayerData->InventorySlots.Add(InInventorySlots.SlotIDs[i], InInventorySlots.Slots[i]);
		}
	}

	InitSlotsDelegate.Broadcast(InInventorySlots.SlotIDs);
}

void AMobyGamePlayerState::ServerCallClientUpdateSlot_Implementation(int32 InID, const FSlotData& InNetSlotData)
{
	if (FSlotData* InSlotData = GetSlotData(InID))
	{
		*InSlotData = InNetSlotData;
	}

	UpdateSlotDelegate.Broadcast(InID);
}

void AMobyGamePlayerState::ServerCallClientStartUpdateCD_Implementation(int32 InID, const FSlotData& InNetSlotData)
{
	if (FSlotData* InSlotData = GetSlotData(InID))
	{
		*InSlotData = InNetSlotData;
	}

	StartUpdateCDSlotDelegate.Broadcast(InID);
}

void AMobyGamePlayerState::ServerCallClientEndUpdateCD_Implementation(int32 InID, const FSlotData& InNetSlotData)
{
	if (FSlotData* InSlotData = GetSlotData(InID))
	{
		*InSlotData = InNetSlotData;
	}

	EndUpdateCDSlotDelegate.Broadcast(InID);
}

void AMobyGamePlayerState::TickData(float DeltaSeconds)
{
	if (GetLocalRole() == ENetRole::ROLE_Authority)
	{
		Skill(DeltaSeconds);

		Buff(DeltaSeconds);

		Gold(DeltaSeconds);

		Sale(DeltaSeconds);

		Recovery(DeltaSeconds);

		Assist(DeltaSeconds);
	}
}

FSlotData* AMobyGamePlayerState::GetSlotData(int32 InSlotID)
{
	if (FSlotData *InInventorySlot = GetInventorySlotData(InSlotID))
	{
		return InInventorySlot;
	}
	else if (FSlotData* InSkillSlot = GetSkillSlotData(InSlotID))
	{
		return InSkillSlot;
	}

	return NULL;
}

FSlotData* AMobyGamePlayerState::GetSkillSlotData(int32 InSkillID)
{
	if (PlayerData->SkillSlots.Contains(InSkillID))
	{
		return &PlayerData->SkillSlots[InSkillID];
	}

	return NULL;
}

void AMobyGamePlayerState::RecursionCreateSkillSlot()
{
	RecursionCreateSlot(PlayerData->SkillSlots,PlayerData->InventorySlots);
}

void AMobyGamePlayerState::RecursionCreateSlot(TMap<int32, FSlotData>& InCreate, const TMap<int32, FSlotData>& InCompare)
{
	int32 InSlotID = FMath::RandRange(0, 9999999);
	if (!InCreate.Contains(InSlotID) && !InCompare.Contains(InSlotID))
	{
		InCreate.Add(InSlotID, FSlotData());
	}
	else
	{
		RecursionCreateSlot(InCreate, InCompare);
	}
}

void AMobyGamePlayerState::InitSlotSkill()
{
	if (const FCharacterTable *InCharacterTable = MethodUnit::GetCharacterTableByPlayerID(GetWorld(), GetPlayerId()))
	{
		auto AddSlotToSkill = [&](const FSkill& InSkill)
		{
			for (auto& Tmp : PlayerData->SkillSlots)
			{
				if (Tmp.Value.SlotID == INDEX_NONE)
				{
					Tmp.Value.SlotID = InSkill.ID;
					Tmp.Value.SlotICO = InSkill.Icon;
					Tmp.Value.Number = INDEX_NONE;
					Tmp.Value.CD = 0.f;

					AddSlotAttributes(Tmp.Key, InSkill.ID);
					break;
				}
			}
		};

		AddSlotToSkill(InCharacterTable->QSkill);
		AddSlotToSkill(InCharacterTable->WSkill);
		AddSlotToSkill(InCharacterTable->ESkill);
		AddSlotToSkill(InCharacterTable->RSkill);
	}
}

int32 AMobyGamePlayerState::GetSkillID(int32 InSlotID)
{
	for (auto& Tmp : PlayerData->SkillSlots)
	{
		if (Tmp.Key == InSlotID)
		{
			return Tmp.Value.SlotID;
		}
	}

	return INDEX_NONE;
}

void AMobyGamePlayerState::Buy_Implementation(int32 InSlotID)
{
	if (const FSlotTable *InTable = GetSlotTableTemplate(InSlotID))
	{
		int32 NewGold = GetItemAndCheckGold(InTable);
		if (PlayerData->Gold >= NewGold)//????㹻???
		{		
			if (AddSlotToInventory(InSlotID))
			{
				PlayerData->Gold -= NewGold;
			}
		}
	}
}

void AMobyGamePlayerState::Sell_Implementation(int32 InSlotID, int32 InItemID)
{
	Transaction(InSlotID, InItemID,0.5f);
}

void AMobyGamePlayerState::CancellationOfOrder_Implementation(int32 InSlotID, int32 InItemID)
{
	Transaction(InSlotID, InItemID);
}

void AMobyGamePlayerState::Transaction(int32 InSlotID, int32 InItemID, float Discount /*= 1.0f*/)
{
	if (const FSlotTable* InTable = GetSlotTableTemplate(InItemID))
	{
		if (FSlotData* InSlotData = GetInventorySlotData(InSlotID))
		{
			//??????
			if (InSlotData->Number > 0)
			{
				InSlotData->Number--;
				CheckInventory(InSlotID);
			}
			else
			{
				InSlotData->Reset();
				PlayerData->SlotAttributes->Remove(InSlotID);

				//???????
				if (AMobyGameState* InState = GetWorld()->GetGameState<AMobyGameState>())
				{
					//??´?????????
					InState->RequestCharacterAttribute(
						GetPlayerId(),
						GetPlayerId(),
						ECharacterAttributeType::ATTR_NONE);
				}
			}

			//ȫ??˻?˿?
			PlayerData->Gold += (InTable->SlotGold * Discount);

			//֪ͨ?ͻ??????I
			ServerCallClientUpdateSlot(InSlotID, *InSlotData);
		}
	}
}

void AMobyGamePlayerState::ResponseCharacterAttribute_Implementation(int32 InPlayerID, const ECharacterAttributeType Type, float InValue)
{
	if (AMobyGameState *InGameState = GetWorld()->GetGameState<AMobyGameState>())
	{
		InGameState->ResponseCharacterAttribute(InPlayerID, Type, InValue);
	}
}

void AMobyGamePlayerState::ResponseCharacterAttributes_Implementation(int64 InPlayerID, const FCharacterAttribute& InAttr)
{
	if (AMobyGameState* InGameState = GetWorld()->GetGameState<AMobyGameState>())
	{
		InGameState->ResponseCharacterAttributes(InPlayerID, InAttr);
	}
}

void AMobyGamePlayerState::UpdateTargetInfo(const int64& InPlayerID)
{
	//???D
	FLookPlayerInfoNetPackage InfoNetPackage;
	InfoNetPackage.PlayerID = InPlayerID;

	TArray<FBuffNetPackage> InBuffNetPackage;

	//2.???nventory
	MethodUnit::ServerCallAllPlayerState<AMobyGamePlayerState>(GetWorld(), [&](AMobyGamePlayerState* InPlayerState)->MethodUnit::EServerCallType
	{
		if (InPlayerState->GetPlayerId() == InPlayerID)
		{
			//֪ͨ
			InPlayerState->GetInventorySlotNetPackage(InfoNetPackage.SlotDataNetPackage);
			
			//???buf??
			InPlayerState->GetBuffInfo(InBuffNetPackage);

			return MethodUnit::EServerCallType::PROGRESS_COMPLETE;
		}

		return MethodUnit::EServerCallType::INPROGRESS;
	});

	ServerCallClientUpdateLookPlayerInfo(InfoNetPackage);

	if (InBuffNetPackage.Num())
	{
		ServerCallClientAddBuffs(InBuffNetPackage);
	}

	//3.?????
	if (AMobyGameState *InState = GetWorld()->GetGameState<AMobyGameState>())
	{
		InState->RequestCharacterAttribute(GetPlayerId(),InPlayerID,ECharacterAttributeType::ATTR_NONE);
	}
}

void AMobyGamePlayerState::ServerCallClientUpdateLookPlayerInfo_Implementation(const FLookPlayerInfoNetPackage& InInfoNetPackage)
{
	if (SimpleBindLookPlayerInfoDelegate.IsBound())
	{
		SimpleBindLookPlayerInfoDelegate.Execute(InInfoNetPackage);
	}
	else
	{
		GThread::Get()->GetCoroutines().BindLambda(0.3f,
		[&](const FLookPlayerInfoNetPackage& InInfoNetPackage)
		{
			ServerCallClientUpdateLookPlayerInfo(InInfoNetPackage);
		},InInfoNetPackage);
	}
}

void AMobyGamePlayerState::ServerCallClientUpdateHideUI_Implementation()
{
	if (HidTopPlanelDelegate.IsBound())
	{
		HidTopPlanelDelegate.Execute();
	}
	else
	{
		GThread::Get()->GetCoroutines().BindLambda(0.3f,
		[&]()
		{
			ServerCallClientUpdateHideUI();
		});
	}
}

const FAssistPlayer* AMobyGamePlayerState::GetLastAssist()
{
	return Assists.GetLastAssist();
}

const TArray<FAssistPlayer>& AMobyGamePlayerState::GetAssists()
{
	return Assists.GetAssists();
}

void AMobyGamePlayerState::AddAssist(const int64& InPlayerID)
{
	Assists.AddAssist(InPlayerID);
}

void AMobyGamePlayerState::ServerCallClientUpdateKillMsg_Implementation(const FKillNetPackage& KillNetPackage)
{
	if (KillMsgDelegate.IsBound())
	{
		KillMsgDelegate.Execute(KillNetPackage);
	}
	else
	{
		GThread::Get()->GetCoroutines().BindLambda(0.3f,
		[&](const FKillNetPackage& InKillNetPackage)
		{
			ServerCallClientUpdateKillMsg(InKillNetPackage);
		},KillNetPackage);
	}
}

void AMobyGamePlayerState::RequestAllCharacterTeamsAttribute_Implementation()
{
	TArray<FPlayerTeamNetPackage> TeamNetPackage;
	//????Ϣ
	if (AMobyGameState *InGameState = GetWorld()->GetGameState<AMobyGameState>())
	{
		MethodUnit::ServerCallAllPlayerState<AMobyGamePlayerState>(GetWorld(),
		[&](AMobyGamePlayerState* InPlayerState)->MethodUnit::EServerCallType
		{
			TeamNetPackage.Add(FPlayerTeamNetPackage());
			FPlayerTeamNetPackage &TeamNet = TeamNetPackage.Last();
			
			//????????
			for (auto &Tmp : InPlayerState->GetPlayerData()->InventorySlots)
			{
				TeamNet.SlotDataNetPackage.SlotIDs.Add(Tmp.Key);
				TeamNet.SlotDataNetPackage.Slots.Add(Tmp.Value);
			}

			//????????
			//????????Ϣ
			InPlayerState->GetPlayerKillInfo(TeamNet.PlayerInfo.KillInfo);

			//?????
			TeamNet.PlayerInfo.PlayerID = InPlayerState->GetPlayerId();
			if(const FCharacterAttribute * InCharacterAttribute = MethodUnit::GetCharacterAttributeByPlayerID(GetWorld(), InPlayerState->GetPlayerId()))
			{
				TeamNet.PlayerInfo.CharacterLevel = InCharacterAttribute->Lv;
			}

			if (const FCharacterTable* InPlayerCharacterTable = MethodUnit::GetCharacterTableByPlayerID(GetWorld(), InPlayerState->GetPlayerId()))
			{
				TeamNet.PlayerInfo.PlayerIcon = InPlayerCharacterTable->CharacterIcon;
			}

			//??????Ϣ
			if (AMobyPawn *InPawn = InPlayerState->GetPawn<AMobyPawn>())
			{
				if (AMobyGameCharacter *InCharacter = InPawn->GetControllerCharacter())
				{
					if (InCharacter->IsDie())
					{
						TeamNet.PlayerInfo.DeathTime = InGameState->GetRebornTime(InCharacter);
					}
				}
			}

			return MethodUnit::EServerCallType::INPROGRESS;
		});
	}

	ResponseAllCharacterTeamsAttribute(TeamNetPackage);
}

void AMobyGamePlayerState::ResponseAllCharacterTeamsAttribute_Implementation(const TArray<FPlayerTeamNetPackage>& TeamNetPackage)
{
	if (SimplePlayerTeamDelegate.IsBound())
	{
		SimplePlayerTeamDelegate.Execute(TeamNetPackage);
	}
	else
	{
		GThread::Get()->GetCoroutines().BindLambda(0.3f,
		[&](const TArray<FPlayerTeamNetPackage>& TeamNewNetPackage)
		{
			ResponseAllCharacterTeamsAttribute(TeamNewNetPackage);
		}, TeamNetPackage);
	}
}

void AMobyGamePlayerState::GetPlayerKillInfo(FPlayerKillInfoNetPackage& InNetPackage)
{
	InNetPackage.Assists = GetPlayerData()->Assists;
	InNetPackage.Kill = GetPlayerData()->Kill;
	InNetPackage.Killed = GetPlayerData()->Killed;
	InNetPackage.KillDogFace = GetPlayerData()->KillDogFace;
}

void AMobyGamePlayerState::ServerCallClientUpdateKillInfo_Implementation(const FPlayerKillInfoNetPackage& InNetPackage)
{
	if (SimplePlayerKillInfoDelegate.IsBound())
	{
		SimplePlayerKillInfoDelegate.Execute(InNetPackage);
	}
	else
	{
		GThread::Get()->GetCoroutines().BindLambda(0.3f,
		[&](const FPlayerKillInfoNetPackage& InNewNetPackage)
		{
			ServerCallClientUpdateKillInfo(InNewNetPackage);
		}, InNetPackage);
	}
}

void AMobyGamePlayerState::ServerCallClientUpdateTeamKillInfo_Implementation(int32 InFriendly, int32 InEnemy)
{
	if (TeamKillInfoDelegate.IsBound())
	{
		TeamKillInfoDelegate.Execute(InFriendly, InEnemy);
	}
	else
	{
		GThread::Get()->GetCoroutines().BindLambda(0.3f,
		[&](int32 InFriendlyNumber, int32 InEnemyNumber)
		{
			ServerCallClientUpdateTeamKillInfo(InFriendlyNumber, InEnemyNumber);
		}, InFriendly, InEnemy);
	}
}

void AMobyGamePlayerState::UpdateKillInfo()
{
	FPlayerKillInfoNetPackage InKillNetPackage;
	GetPlayerKillInfo(InKillNetPackage);
	ServerCallClientUpdateKillInfo(InKillNetPackage);
}

void AMobyGamePlayerState::ReleaseSkill_Implementation()
{
	if (AMobyPawn* InPawn = GetPawn<AMobyPawn>())
	{
		//????????????
		if (AMobyGamePlayerCharacter * InCharacter = Cast<AMobyGamePlayerCharacter>(InPawn->GetControllerCharacter()))
		{
			InCharacter->bPressSkillKey = false;
		}
	}
}

void AMobyGamePlayerState::ServerCallClientAddBuffs_Implementation(const TArray<FBuffNetPackage>& InBuffNetPackage)
{
	if (UpdateBuffInfosDelegate.IsBound())
	{
		UpdateBuffInfosDelegate.Execute(InBuffNetPackage);
	}
	else
	{
		GThread::Get()->GetCoroutines().BindLambda(0.3f,
		[&](const TArray<FBuffNetPackage>& InBuffNetPackage_inst)
		{
			ServerCallClientAddBuffs(InBuffNetPackage_inst);
		}, InBuffNetPackage);
	}
}

void AMobyGamePlayerState::GetBuffInfo(TArray<FBuffNetPackage>& InNetPakage)
{
	for (auto& Tmp : BuffSlotQueue)
	{
		if (FSlotAttribute* InAttribute = &Tmp.Value)
		{
			if (InAttribute->Type == ESlotAttributeType::SLOTATTRIBUTETYPE_CONTINUED)
			{
				InNetPakage.Add(FBuffNetPackage());
				FBuffNetPackage& TmpNetPakage = InNetPakage.Last();
				TmpNetPakage.SlotID = InAttribute->ID;
				TmpNetPakage.MaxCD = InAttribute->CD.Value;
			}
		}
	}
}

void AMobyGamePlayerState::AddGold(int32 InNewGold)
{
	PlayerData->Gold += InNewGold;
	if (AMobyPawn* InPawn = GetPawn<AMobyPawn>())
	{
		FVector Location = InPawn->GetControllerCharacter()->GetActorLocation();
		ServerCallClientAddGold(InNewGold, Location);
	}
}

void AMobyGamePlayerState::ServerCallClientAddGold_Implementation(int32 InNewGold,const FVector &Location)
{
	if (AMobyPawn *InPawn = GetPawn<AMobyPawn>())
	{
		InPawn->ServerCallClientSpawnDrawGoldText(
			Location,
			InNewGold,
			9.f,
			FColor::Yellow);
	}
}

void AMobyGamePlayerState::AddSkillSlotPoint(int32 InSlotID)
{
	int32 InSkillID = GetSkillID(InSlotID);
	if (InSkillID != INDEX_NONE)
	{
		if (FSlotAttribute* InSkillData = GetSlotAttribute(InSkillID))
		{
			InSkillData->UpdateLevel();
		}
	}
}

void AMobyGamePlayerState::UpdateSkillLv_Implementation(int32 InUIID)
{
	auto GetCharacterLv = [&]()->int32
	{
		if (AMobyGameState *InGameState = GetWorld()->GetGameState<AMobyGameState>())
		{
			if (FCharacterAttribute *InAttribute= InGameState->GetCharacterAttribute(GetPlayerId()))
			{
				return InAttribute->Lv;
			}
		}

		return INDEX_NONE;
	};

	FSkillUpNetPackage InUpNetPackage;
	if (GetPlayerData()->SkillPoint >= 1)
	{
		if (FSlotAttribute *InSkillAttribute = GetSlotAttribute(InUIID))
		{
			if (InSkillAttribute->Lv < 3)
			{
				InSkillAttribute->UpdateLevel();
				GetPlayerData()->SkillPoint--;

				//???
				InUpNetPackage.SlotID = InUIID;
				InUpNetPackage.Lv = InSkillAttribute->Lv;

				if (InSkillAttribute->LimitCondition.Num())
				{
					int32 LimitLv = InSkillAttribute->LimitCondition[0];
					int32 CharacterLv = GetCharacterLv();
					if (CharacterLv == INDEX_NONE)
					{
						return;
					}

					if (CharacterLv >= LimitLv)
					{
						InSkillAttribute->LimitCondition.Remove(LimitLv);
						if (GetPlayerData()->SkillPoint <= 0)
						{
							//֪ͨ?ͻ???????????
							InUpNetPackage.bHidAllSlot = true;
							InUpNetPackage.bEnableCurrentSlot = true;
						}
						else
						{
							if (InSkillAttribute->LimitCondition.IsValidIndex(0))
							{
								LimitLv = InSkillAttribute->LimitCondition[0];
								if (CharacterLv >= LimitLv)
								{
									//ȫ??????ֻ??µ?ǰ??
									InUpNetPackage.bHidAllSlot = false;
									InUpNetPackage.bEnableCurrentSlot = true;
								}
								else
								{
									//????????????
									InUpNetPackage.bHidAllSlot = false;
									InUpNetPackage.bEnableCurrentSlot = false;
								}
							}
							else
							{
								//??ǰ?ļ??????
								InUpNetPackage.bHidAllSlot = false;
								InUpNetPackage.bEnableCurrentSlot = false;
							}
						}
					}
				}
				else
				{
					if (GetPlayerData()->SkillPoint <= 0)
					{
						InUpNetPackage.bHidAllSlot = true;
						InUpNetPackage.bEnableCurrentSlot = true;
					}
					else
					{
						InUpNetPackage.bHidAllSlot = false;
						InUpNetPackage.bEnableCurrentSlot = true;
					}
				}

				ServerCallClientUpLvSkill(InUpNetPackage);
			}
		}
	}
}

void AMobyGamePlayerState::ServerCallClientUpLvSkill_Implementation(const FSkillUpNetPackage& InUpNetPackage)
{
	if (UpdateSkillLvDelegate.IsBound())
	{
		UpdateSkillLvDelegate.Execute(InUpNetPackage);
	}
	else
	{
		GThread::Get()->GetCoroutines().BindLambda(0.3f,
		[&](const FSkillUpNetPackage& InNewUpNetPackage)
		{
			ServerCallClientUpLvSkill(InNewUpNetPackage);
		}, InUpNetPackage);
	}	
}

void AMobyGamePlayerState::ShowSkillUp_Implementation(const TArray<int32>& InUpNetPackage)
{
	if (ShowSkillUpDelegate.IsBound())
	{
		ShowSkillUpDelegate.Execute(InUpNetPackage);
	}
	else
	{
		GThread::Get()->GetCoroutines().BindLambda(0.3f,
		[&](const TArray<int32>& InNewUpNetPackage)
		{
			ShowSkillUp(InNewUpNetPackage);
		}, InUpNetPackage);
	}	
}

//???????????????????????????????????????ͻ???
void AMobyGamePlayerState::ShowSkillLv()
{
	TArray<int32> LimitSlotIDs;
	for (auto &Tmp : PlayerData->SkillSlots)
	{
		if (FSlotAttribute *SkillAttribute = GetSlotAttribute(Tmp.Key))
		{
			//???Ƿ???
			if (SkillAttribute->Lv >= 3)
			{
				LimitSlotIDs.Add(Tmp.Key);
				continue;
			}
			else
			{
				if (SkillAttribute->LimitCondition.IsValidIndex(0))
				{
					int32 LimitLv = SkillAttribute->LimitCondition[0];
					if (SkillAttribute->Lv < LimitLv)
					{
						//?ȼ????
						if (AMobyGameState* InState = GetWorld()->GetGameState<AMobyGameState>())
						{
							if (const FCharacterAttribute* CharacterAttri = InState->GetCharacterAttribute(GetPlayerId()))
							{
								if (CharacterAttri->Lv < LimitLv)
								{
									LimitSlotIDs.Add(Tmp.Key);
								}
							}
						}
						
						continue;
					}
				}
			}
		}
	}

	ShowSkillUp(LimitSlotIDs);
}

FCharacterAttribute* AMobyGamePlayerState::GetCharacterAttribute()
{
	if (AMobyGameState *InGameState = GetWorld()->GetGameState<AMobyGameState>())
	{
		return InGameState->GetCharacterAttribute(GetPlayerId());
	}

	return NULL;
}

bool AMobyGamePlayerState::IsSlotAttributesSkill(int32 InSlotID)
{
	if (const FSlotAttribute* InSlotAttribute = GetSlotAttributeTemplate(InSlotID))
	{
		return InSlotAttribute->Type == ESlotAttributeType::SLOTATTRIBUTETYPE_SKILL;
	}

	return false;
}

bool AMobyGamePlayerState::UseMana(const FSlotAttribute* InSlotAttribute)
{
	if (AMobyGameState* InState = GetWorld()->GetGameState<AMobyGameState>())
	{
		if (FCharacterAttribute* InCharacterAttribute = InState->GetCharacterAttribute(GetPlayerId()))
		{
			if (InCharacterAttribute->UseMana(InSlotAttribute->ConsumeMana))
			{
				//????
				InState->RequestCharacterAttribute(GetPlayerId(), GetPlayerId(), ECharacterAttributeType::ATTR_MANA);

				//?㲥????????
				if (AMobyPawn* InPawn = GetPawn<AMobyPawn>())
				{
					InState->NetMulticastCharacterAttribute(InPawn->GetControllerCharacter(), InCharacterAttribute->GetManaPercentage(), ECharacterAttributeType::ATTR_MANA);
				}

				return true;
			}		
		}
	}

	return false;
}

void AMobyGamePlayerState::Buff(float DeltaSeconds)
{
	if (AMobyGameState* InGame = MethodUnit::GetGameState(GetWorld()))
	{
		if (AMobyPawn* InMobyPawn = GetPawn<AMobyPawn>())
		{
			// ???????
			{
				if (FCharacterAttribute* InCharacterAttribute = GetCharacterAttribute())
				{
					TArray<int32> RemoveSlots;
					for (auto& Tmp : BuffSlotQueue)
					{
						Tmp.Value.CD.Value -= DeltaSeconds;
						if (Tmp.Value.CD.Value <= 0.f || InCharacterAttribute->Health <= 0.f)
						{
							Tmp.Value.CD.Value = 0.f;

							if (FSlotAttribute* InAttribute = &Tmp.Value)
							{
								//buf ֻ????Ʒ buf
								if (InAttribute->Type == ESlotAttributeType::SLOTATTRIBUTETYPE_CONTINUED)
								{
									InGame->ServerCallClientEndBuff(GetPlayerId(), InAttribute->ID);
								}

								//????
								//CheckInventory(Tmp.Key);

								//???
							//	ServerCallClientEndUpdateCD(Tmp.Key, *Tmp.Value);

								if (AMobyGameCharacter* InCharacter = InMobyPawn->GetControllerCharacter())
								{
									if (InAttribute->EffectType == ESkillEffectType::EFFECT_LIMIT)//??
									{
										InCharacter->SetLimit(false);
									}
									else if (InAttribute->EffectType == ESkillEffectType::EFFECT_SILENT)//???
									{
										InCharacter->SetSilent(false);
									}
									else if (InAttribute->EffectType == ESkillEffectType::EFFECT_VERTIGO)//ѣ?
									{
										InCharacter->SetVertigo(false);
									}
								}
							}

							RemoveSlots.Add(Tmp.Key);
						}
					}

					for (auto& Tmp : RemoveSlots)
					{
						BuffSlotQueue.Remove(Tmp);
					}
				}
			}

			//
			//buffϵͳ???
			{
				//???
				BuffTime += DeltaSeconds;
				if (BuffTime >= 1.0f)
				{
					auto UpdateAttrValue = [&](const FSlotAttributeValue& InValue, float& InNewValue, const ECharacterAttributeType Type) ->float
					{
						float LastValue = InNewValue;

						//??ֵ
						InNewValue = NumericalCalculationUnit::GetSlotAttributeValue(InValue, InNewValue);
						if (InNewValue != LastValue) //ֻ??䶯?Ÿ??
						{
							InGame->RequestCharacterAttribute(
								GetPlayerId(),
								GetPlayerId(),
								Type);

							return InNewValue - LastValue;
						}

						return InNewValue - LastValue;
					};

					if (FCharacterAttribute* PlayerAttribute = MethodUnit::GetCharacterAttributeByPlayerID(GetWorld(), GetPlayerId()))
					{
						if (AMobyGamePlayerCharacter* InPlayerCharacter = InMobyPawn->GetControllerCharacter())
						{
							auto ValueChange = [&](float InValueChange, float Ratio, const FLinearColor& InColorTrue, const FLinearColor& InColorFalse)
							{
								if (InValueChange != 0.f)
								{
									if (InValueChange > 0.f)
									{
										InMobyPawn->ServerCallClientSpawnDrawText(InPlayerCharacter->GetActorLocation(), InValueChange, Ratio, InColorTrue);
									}
									else
									{
										InMobyPawn->ServerCallClientSpawnDrawText(InPlayerCharacter->GetActorLocation(), InValueChange, Ratio, InColorFalse);
									}
								}
							};

							BuffTime = 0.f;
							for (auto& Tmp :BuffSlotQueue)
							{
								if (FSlotAttribute* InAttribute = &Tmp.Value)
								{
									if (InAttribute->Type == ESlotAttributeType::SLOTATTRIBUTETYPE_CONTINUED)
									{
										float HelathValueChange = UpdateAttrValue(InAttribute->Health, PlayerAttribute->Health, ECharacterAttributeType::ATTR_HEALTH);
										ValueChange(HelathValueChange, 0.1f, FLinearColor::Green, FLinearColor::Red);

										float ManaValueChange = UpdateAttrValue(InAttribute->Mana, PlayerAttribute->Mana, ECharacterAttributeType::ATTR_MANA);
										ValueChange(ManaValueChange, 0.1f, FLinearColor::Blue, FLinearColor::Black);

										//bool bValueChange = UpdateAttrValue(Tmp.Value.Anger, PlayerAttribute->Anger, ECharacterAttributeType::A);
										if (ManaValueChange != 0.f || HelathValueChange != 0.f)
										{
											//??½??ͷ??ҵ?idget
											InPlayerCharacter->MultCastWidgetInfo(PlayerAttribute->GetHealthPercentage(), PlayerAttribute->GetManaPercentage());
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
}

void AMobyGamePlayerState::Skill(float DeltaSeconds)
{
	if (AMobyGameState* InGame = MethodUnit::GetGameState(GetWorld()))
	{
		if (AMobyPawn* InMobyPawn = GetPawn<AMobyPawn>())
		{
			// ???????	
			TArray<int32> RemoveSlots;
			for (auto& Tmp : PlayerData->SkillSlotQueue)
			{
				Tmp.Value->CD -= DeltaSeconds;
				if (Tmp.Value->CD <= 0.f)
				{
					Tmp.Value->CD = 0.f;
					if (const FSlotTable* InTable = GetSlotTableTemplate(Tmp.Value->SlotID))
					{

					}
					else if (0)
					{

					}

					if (FSlotAttribute* InAttribute = GetSlotAttribute(Tmp.Key))
					{
						//????
						CheckInventory(Tmp.Key);

						//???
						ServerCallClientEndUpdateCD(Tmp.Key, *Tmp.Value);
					}

					RemoveSlots.Add(Tmp.Key);
				}
			}

			for (auto& Tmp : RemoveSlots)
			{
				PlayerData->SkillSlotQueue.Remove(Tmp);
			}
		}
	}
}

void AMobyGamePlayerState::Gold(float DeltaSeconds)
{
	//?????
	GoldTime += DeltaSeconds;
	if (GoldTime >= 1.0f)
	{
		GoldTime = 0.f;
		PlayerData->Gold += 2;
	}
}

void AMobyGamePlayerState::Sale(float DeltaSeconds)
{
	//????
	float Distance = FVector::Dist(ShopLocation, GetPawn()->GetActorLocation());
	TArray<int32> RemoveSlots;
	for (auto& Tmp : PlayerData->SellSlotQueue)
	{
		if (Distance >= 1000.f)
		{
			RemoveSlots.Add(Tmp.Key);
			Tmp.Value->bCancelBuy = false;

			//???
			ServerCallClientUpdateSlot(Tmp.Key, *Tmp.Value);
		}
	}

	for (auto& Tmp : RemoveSlots)
	{
		PlayerData->SellSlotQueue.Remove(Tmp);
	}
}

//??????ָ??????
void AMobyGamePlayerState::Recovery(float DeltaSeconds)
{
	if (AMobyPawn* InMobyPawn = GetPawn<AMobyPawn>())
	{
		if (AMobyGameState* InGame = MethodUnit::GetGameState(GetWorld()))
		{
			RecoveryTime += DeltaSeconds;
			if (RecoveryTime >= 1.0f)
			{
				RecoveryTime = 0.f;
				if (FCharacterAttribute* InPlayerAttribute = GetCharacterAttribute())
				{
					if (InPlayerAttribute->Health > 0.f) //?????ſ?Իָ?
					{
						//I ??Ѫ??
						float TmpMana = 1.5f;
						float TmpHealth = 1.f;
						float Distance = FVector::Dist(InMobyPawn->GetControllerCharacter()->GetActorLocation(), BloodLocation);
						if (Distance < 1000.f)
						{
							TmpHealth = (InPlayerAttribute->GetMaxHealth() / 4.f) * (1.1f - Distance / 1000.f);
							TmpMana = (InPlayerAttribute->GetMaxMana() / 4.f) * (1.1f - Distance / 1000.f);
						}

						//II ?ָ??ӳ?
						if (InPlayerAttribute->Health <= InPlayerAttribute->GetMaxHealth())
						{
							InPlayerAttribute->Health += TmpHealth;

							//?㲥ͷ?????
							InGame->NetMulticastCharacterAttribute(
								InMobyPawn->GetControllerCharacter(),
								InPlayerAttribute->GetHealthPercentage(),
								ECharacterAttributeType::ATTR_HEALTH);

							//??´?????
							InGame->RequestCharacterAttribute(
								GetPlayerId(),
								GetPlayerId(),
								ECharacterAttributeType::ATTR_HEALTH);
						}
						else
						{
							InPlayerAttribute->Health = InPlayerAttribute->GetMaxHealth();
						}

						if (InPlayerAttribute->Mana <= InPlayerAttribute->GetMaxMana())
						{
							InPlayerAttribute->Mana += TmpMana;

							//?㲥ͷ?????
							InGame->NetMulticastCharacterAttribute(
								InMobyPawn->GetControllerCharacter(),
								InPlayerAttribute->GetManaPercentage(),
								ECharacterAttributeType::ATTR_MANA);

							//??´?????
							InGame->RequestCharacterAttribute(
								GetPlayerId(),
								GetPlayerId(),
								ECharacterAttributeType::ATTR_MANA);
						}
						else
						{
							InPlayerAttribute->Mana = InPlayerAttribute->GetMaxMana();
						}
					}
				}
			}
		}
	}
}

void AMobyGamePlayerState::Assist(float DeltaSeconds)
{
	Assists.Tick(DeltaSeconds);
}

FSlotData* AMobyGamePlayerState::GetSlotData(int32 InSlotID, int32& InKey)
{
	//????buff
	for (auto &Tmp :PlayerData->SlotAttributes->Attributes)
	{
		if (Tmp.Value.BuffID == InSlotID)
		{
			InKey = Tmp.Key;
			return GetSlotData(InKey);
		}
	}

	//????????
	for (auto& Tmp : PlayerData->SlotAttributes->Attributes)
	{
		if (Tmp.Value.ID == InSlotID)
		{
			InKey = Tmp.Key;
			return GetSlotData(InKey);
		}
	}

	return NULL;
}

void AMobyGamePlayerState::AddBuff(const FSlotAttribute* InBuffAttribute, int64 InCasterPlayerID)
{
	if (InBuffAttribute)
	{
		if (InBuffAttribute->Type == ESlotAttributeType::SLOTATTRIBUTETYPE_CONTINUED)
		{
			if (AMobyGamePlayerState* InCasterPlayerState = MethodUnit::GetPlayerState(GetWorld(), InCasterPlayerID))
			{
				int32 InKey = INDEX_NONE;
				if (InCasterPlayerState->GetSlotData(InBuffAttribute->ID, InKey))//?????????
				{
					BuffSlotQueue.Add(InKey,*InBuffAttribute);//??Ӷ??

					//?㲥????uff
					CallClientAddBuff(InBuffAttribute);
				}
			}
		}
	}
}

void AMobyGamePlayerState::AddBuff(const FSlotAttribute* InBuffAttribute, int32 InKeyID)
{
	if (InBuffAttribute)
	{
		if (InBuffAttribute->Type == ESlotAttributeType::SLOTATTRIBUTETYPE_CONTINUED)
		{
			BuffSlotQueue.Add(InKeyID, *InBuffAttribute);//??Ӷ??

			//?㲥????uff
			CallClientAddBuff(InBuffAttribute);
		}
	}
}

void AMobyGamePlayerState::AddSkill(FSlotAttribute* InSkillAttribute, int64 InCasterPlayerID)
{
	//?ʱ??ôд
	if (InSkillAttribute)
	{
		//????Ե????Ĺ̶??????
		if (InSkillAttribute->Type == ESlotAttributeType::SLOTATTRIBUTETYPE_SKILL)
		{
			if (AMobyGamePlayerState *InCasterPlayerState = MethodUnit::GetPlayerState(GetWorld(), InCasterPlayerID))
			{
				int32 InKey = INDEX_NONE;
				if (FSlotData *InSlotData = InCasterPlayerState->GetSlotData(InSkillAttribute->ID, InKey))
				{
					AddSlotAttributes(InKey, InSkillAttribute);
					PlayerData->SkillSlotQueue.Add(InKey, InSlotData);//??Ӷ??

					AddBuff(InSkillAttribute->Buff, InKey);
				}
			}
		}
	}
}

void AMobyGamePlayerState::SetLockSkill(bool bCharacterLockSkill)
{
	bLockSkill = bCharacterLockSkill;

	ServerCallClientLockSkill(bLockSkill);
}

void AMobyGamePlayerState::UpdateClient()
{
	for (int32 i = 0; i < 6; i++)
	{
		RecursionCreateInventorySlot();
	}

	for (int32 i = 0; i < 4; i++)
	{
		RecursionCreateSkillSlot();
	}

	if (AMobyGameState* InGameState = MethodUnit::GetGameState(GetWorld()))
	{
		if (FCharacterAttribute* InSlotInstance = InGameState->GetCharacterAttribute(GetPlayerId()))
		{
			InSlotInstance->SetBuff(PlayerData->SlotAttributes.ToSharedRef());
		}
	}

	//֪ͨ
	FSlotDataNetPackage NetInventoryPackage;
	GetInventorySlotNetPackage(NetInventoryPackage);
	ServerCallClientInitInventory(NetInventoryPackage);

	//????????
	InitSlotSkill();

	//֪ͨ
	FSlotDataNetPackage NetSkillPackage;
	GetSkillSlotNetPackage(NetSkillPackage);
	ServerCallClientInitSkill(NetSkillPackage);

	//֪ͨ?????
	if (AMobyGameState* InGameState = MethodUnit::GetGameState(GetWorld()))
	{
		InGameState->RequestCharacterAttribute(GetPlayerId(), GetPlayerId(), ECharacterAttributeType::ATTR_NONE);
	}

	//????ӵ?
	GetPlayerData()->SkillPoint++;

	//?ͻ????ʾ?????? ?ʾ????ӵ??
	ShowSkillLv();
}

void AMobyGamePlayerState::ServerCallClientLockSkill_Implementation(bool bCharacterLockSkill)
{
	if (SimpleLockSkillDelegate.IsBound())
	{
		SimpleLockSkillDelegate.Execute(bCharacterLockSkill);
	}
	else
	{
		GThread::Get()->GetCoroutines().BindLambda(0.3f,
		[&](bool bNewLockSkill)
		{
			ServerCallClientLockSkill(bNewLockSkill);
		}, bCharacterLockSkill);
	}
}

void AMobyGamePlayerState::RecursivelyGetItemID(const FSlotTable* InTable, TArray<int32>& ItemIds)
{
	for (auto &Tmp : InTable->Childrens)
	{
		if (const FSlotTable *InSlotTable = GetSlotTableTemplate(Tmp))
		{
			if (InSlotTable->Childrens.Num() == 0)
			{
				ItemIds.Add(InSlotTable->ID);
			}
			else
			{
				RecursivelyGetItemID(InTable, ItemIds);
			}
		}
	}
}

int32 AMobyGamePlayerState::GetItemAndCheckGold(const FSlotTable* InTable)
{
	int32 NewGlod = 9999999;
	if (!InTable)
	{
		return NewGlod;
	}

	//????????
	NewGlod = InTable->SlotGold;

	//I	  ?ݹ?ȡ??
	TArray<int32> IteamIDs;
	RecursivelyGetItemID(InTable, IteamIDs);

	//II  ??????????Ʒ? 6
	TArray<const FSlotTable*>SlotTables;
	for (auto &ItemID : IteamIDs)
	{
		for (auto &Tmp :*GetInventorySlotData())
		{
			if (Tmp.Value.SlotID != INDEX_NONE)
			{
				if (const FSlotTable* InSlotTable = GetSlotTableTemplate(Tmp.Value.SlotID))
				{
					if (ItemID == InSlotTable->ID)
					{
						SlotTables.Add(InSlotTable);
						break;
					}
				}
			}
		}
	}

	//III ?????
	for (auto &Tmp : SlotTables)
	{
		NewGlod -= Tmp->SlotGold;
	}

	//????????
	if (GetLocalRole() == ENetRole::ROLE_Authority)
	{
		//I  ????????(ҲҪ??µ???????)
		for (auto &Tmp : SlotTables)
		{
			for (auto &TmpSlot : PlayerData->InventorySlots)//?Ʒ????
			{
				if (TmpSlot.Value.SlotID != INDEX_NONE)
				{
					if (TmpSlot.Value.SlotID == Tmp->ID)
					{
						TmpSlot.Value.Reset();
						PlayerData->SlotAttributes->Remove(TmpSlot.Key);

						ServerCallClientUpdateSlot(TmpSlot.Key, TmpSlot.Value);
						break;
					}
				}
			}
		}

		//II ??¿ͻ?????Ϣ(??????
	}

	return NewGlod;
}

bool AMobyGamePlayerState::IsSkillTip(int32 InSlotID)
{
	//FSkill
	int32 SkillID=  GetSkillID(InSlotID);
	if (SkillID != INDEX_NONE)
	{
		if (AMobyGameState *InGameState = GetWorld()->GetGameState<AMobyGameState>())
		{
			if (const FSkill* InSkill = InGameState->GetSkillBySkillID(SkillID))
			{
				return InSkill->SkillTip != NULL;
			}
		}
	}

	return false;
}

void AMobyGamePlayerState::ShowAttackTip(int32 InSlotID, bool bShow)
{
	//FSkill
	int32 SkillID = GetSkillID(InSlotID);
	if (SkillID != INDEX_NONE)
	{
		if (AMobyPawn *InPawn = GetPawn<AMobyPawn>())
		{
			if (AMobyGamePlayerCharacter* InPlayerCharacter = InPawn->GetControllerCharacter())
			{
				if (bShow)
				{
					if (AMobyGameState* InGameState = GetWorld()->GetGameState<AMobyGameState>())
					{
						if (const FSkill* InSkill = InGameState->GetSkillBySkillID(SkillID))
						{
							InPlayerCharacter->SetSkillTip(InSkill->SkillTip);
						}
					}
				}
				else
				{
					InPlayerCharacter->SetSkillTip(NULL);
				}
			}
		}
	}
}

void AMobyGamePlayerState::ServerCallClientGameOver_Implementation(bool bVictory)
{
	if (GameOverDelegate.IsBound())
	{
		GameOverDelegate.Execute(bVictory);
	}
	else
	{
		GThread::Get()->GetCoroutines().BindLambda(0.3f,
		[&](bool bNewVictory)
		{
			ServerCallClientGameOver(bNewVictory);
		}, bVictory);
	}
}

void AMobyGamePlayerState::ServerCallClientDie_Implementation(float InDeathTime)
{
	if (SimpleDieDelegate.IsBound())
	{
		SimpleDieDelegate.Execute(InDeathTime);
	}
	else
	{
		GThread::Get()->GetCoroutines().BindLambda(0.3f,
		[&](float InNewDeathTime)
		{
			ServerCallClientDie(InNewDeathTime);
		}, InDeathTime);
	}
}

void AMobyGamePlayerState::Reborn()
{
	if (SimpleBornDelegate.IsBound())
	{
		SimpleBornDelegate.Execute();
	}
	else
	{
		GThread::Get()->GetCoroutines().BindLambda(0.3f, [&](){ Reborn();});
	}
}

void AMobyGamePlayerState::GoHome_Implementation()
{
	if (AMobyPawn *InPawn = GetPawn<AMobyPawn>())
	{
		InPawn->GetControllerCharacter()->GoHome();
	}
}

void AMobyGamePlayerState::StartGoHomeAnim_Implementation()
{
	if (const FCharacterTable *InCharacterTable = MethodUnit::GetCharacterTableByPlayerID(GetWorld(), GetPlayerId()))
	{
		if (InCharacterTable->GoHomeAnim)
		{
			if (AMobyPawn* InPawn = GetPawn<AMobyPawn>())
			{
				if (AMobyGamePlayerCharacter* InCharacter = InPawn->GetControllerCharacter())
				{
					InCharacter->MultCastPlayerAnimMontage(InCharacterTable->GoHomeAnim);
				}
			}
		}
	}
}

bool AMobyGamePlayerState::IsScopeStore()
{
	if (AMobyPawn* InPawn = GetPawn<AMobyPawn>())
	{
		if (AMobyGamePlayerCharacter* InCharacter = InPawn->GetControllerCharacter())
		{
			float Distance = FVector::Dist(InCharacter->GetActorLocation(), ShopLocation);
			if (Distance < 1000.f)
			{
				return true;
			}
		}
	}

	return false;
}

void AMobyGamePlayerState::EndGoHomeAnim_Implementation()
{
	if (AMobyPawn* InPawn = GetPawn<AMobyPawn>())
	{
		if (AMobyGamePlayerCharacter* InCharacter = InPawn->GetControllerCharacter())
		{
			InCharacter->MultCastPlayerStopAnimMontage();
		}
	}
}

void AMobyGamePlayerState::ServerCallClientUpdateShopPos_Implementation(const FVector& InLocation)
{
	ShopLocation = InLocation;
}

void AMobyGamePlayerState::UpdateSpawnPointLocation()
{
	//???????Ӫ??̵???????ص???
	TArray<AActor*> SpawnPointArrays;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ACharacterSpawnPoint::StaticClass(), SpawnPointArrays);
	for (auto& Tmp : SpawnPointArrays)
	{
		if (ACharacterSpawnPoint* InShopSpawnPoint = Cast<ACharacterSpawnPoint>(Tmp))
		{
			if (InShopSpawnPoint->GetCharacterType() == ECharacterType::BOSS_SHOP)
			{
				if (InShopSpawnPoint->GetType() == PlayerData->Team)
				{
					ShopLocation = InShopSpawnPoint->GetActorLocation();
					ServerCallClientUpdateShopPos(ShopLocation);//?????ͻ???
				}
			}
			else if (InShopSpawnPoint->GetCharacterType() == ECharacterType::BLOOD_POOL)
			{
				if (InShopSpawnPoint->GetType() == PlayerData->Team)
				{
					BloodLocation = InShopSpawnPoint->GetActorLocation();
				}
			}
		}
	}

}
