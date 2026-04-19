// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "Table/SlotAttribute.h"
#include "Data/System/AssistSystem.h"
#include "Data/MisData.h"
#include "Table/CharacterAttribute.h"
#include "MobyGamePlayerState.generated.h"

class UPlayerDataComponent;
class UDataTable;
struct FSlotTable;
struct FAssistPlayer;
//struct FAssistSystem;
/**
 * dsad DECLARE_MULTICAST_DELEGATE_ThreeParams
 */
DECLARE_DELEGATE_OneParam(FSimpleDieDelegate, float)
DECLARE_DELEGATE_OneParam(FSimpleLockSkillDelegate, bool)
DECLARE_DELEGATE_OneParam(FSimpleShowSkillLvDelegate, const TArray<int32>&)
DECLARE_DELEGATE_OneParam(FSimpleUpdateSkillLvDelegate, const FSkillUpNetPackage&)
DECLARE_DELEGATE_OneParam(FSimpleUpdateBuffInfosDelegate,const TArray<FBuffNetPackage>&)
DECLARE_DELEGATE_TwoParams(FSimpleTeamKillInfoDelegate, int32,int32)
DECLARE_DELEGATE_OneParam(FSimplePlayerKillInfoDelegate, const FPlayerKillInfoNetPackage&)
DECLARE_DELEGATE_OneParam(FSimplePlayerTeamDelegate, const TArray<FPlayerTeamNetPackage>&)
DECLARE_DELEGATE_OneParam(FSimpleBindPlayerKillMsgDelegate, const FKillNetPackage&)
DECLARE_DELEGATE_OneParam(FSimpleBindLookPlayerInfoDelegate, const FLookPlayerInfoNetPackage&)
DECLARE_MULTICAST_DELEGATE_OneParam(FSimpleOneKeyDelegate,int32)
DECLARE_MULTICAST_DELEGATE_OneParam(FSimpleOneKeysDelegate, const TArray<int32>&)

UCLASS()
class MOBYGAME_API AMobyGamePlayerState : public APlayerState
{
	GENERATED_BODY()

	friend class AMobyGameGameMode;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BaseAttrubute", meta = (AllowPrivateAccess = "true"))
	UPlayerDataComponent* PlayerData;

public:
	virtual void ClientInitialize(class AController* C);

public:
	FSimpleOneKeysDelegate		InitSlotsDelegate;
	FSimpleOneKeyDelegate		UpdateSlotDelegate;
	FSimpleOneKeyDelegate		StartUpdateCDSlotDelegate;
	FSimpleOneKeyDelegate		EndUpdateCDSlotDelegate;
	//buf
public:
	FSimpleUpdateBuffInfosDelegate  UpdateBuffInfosDelegate;

public:
	FSimpleBindLookPlayerInfoDelegate SimpleBindLookPlayerInfoDelegate;
	FSimpleDelegate				HidTopPlanelDelegate;

public:
	FSimpleBindPlayerKillMsgDelegate KillMsgDelegate;
	FSimplePlayerTeamDelegate SimplePlayerTeamDelegate;
	FSimplePlayerKillInfoDelegate SimplePlayerKillInfoDelegate;
	FSimpleTeamKillInfoDelegate TeamKillInfoDelegate;

	//Skill
public:
	FSimpleUpdateSkillLvDelegate UpdateSkillLvDelegate;
	FSimpleShowSkillLvDelegate ShowSkillUpDelegate;

	FSimpleLockSkillDelegate SimpleLockSkillDelegate;
	FSimpleLockSkillDelegate GameOverDelegate;

	//?????????
public:
	FSimpleDieDelegate SimpleDieDelegate;
	FSimpleDelegate  SimpleBornDelegate;

public:
	AMobyGamePlayerState();

public:
	void AddGold(int32 InNewGold);
	void AddSkillSlotPoint(int32 InSlotID);

	//ģ????
public:
	const FSlotTable* GetSlotTableTemplate(int32 InID);
	const FSlotAttribute* GetSlotAttributeTemplate(int32 InID);
	const TArray<FSlotTable*>* GetSlotTablesTemplate();
	const TArray<FSlotAttribute*>* GetSlotAttributesTemplate();

	//??lotʵ??Ĳ??(????)
public:
	FSlotAttribute* GetSlotAttribute(int32 InSlotID);
	bool IsCDValid(int32 InID);
	FSlotData* GetSlotData(int32 InSlotID);
	FSlotData* GetSlotData(int32 InSlotID,int32 &InKey);

public:
	const TArray<FAssistPlayer>& GetAssists();
	void AddAssist(const int64& InPlayerID);
	const FAssistPlayer* GetLastAssist();

	FCharacterAttribute* GetCharacterAttribute();

	//????Բ??
public:
	//?????????????Ҳ???uff
	bool IsSlotAttributesContinued(int32 InSlotID);
	bool IsSlotAttributesSkill(int32 InSlotID);
	bool AddSlotAttributes(int32 InKey, const FSlotAttribute* InSlotData);
	bool AddSlotAttributes(int32 InKey, int32 InSlotID);
	bool RecursionAddSlotAttributes(int32 InSlotID);    

	//Inventory ?Ʒ???
public:
	bool AddSlotToInventory(int32 InSlotID);
	bool IsInventorySlotValid();
	bool IsInventorySlotValid(int32 InInventoryID);
	TMap<int32, FSlotData>* GetInventorySlotData();
	FSlotData* GetInventorySlotData(int32 InInvetoryID);
	void GetInventoryAllKeys(TArray<int32>& InKeys);
	void CheckInventory(int32 InInvetoryID);
	void RecursionCreateInventorySlot();
	bool IsExistInInventory(int32 InItemID);

	//skill ??????
public:
	FSlotData* GetSkillSlotData(int32 InSkillID);
	FSlotAttribute* GetSlotAttributeBySkillID(int32 InSkillID);
	void RecursionCreateSkillSlot();
	void InitSlotSkill();
	void GetSkillAllKeys(TArray<int32>& InKeys);
	int32 GetSkillID(int32 InSlotID);//ͨ???ID ???ʵ?ʵļ??ID

	//RPC??ز??
public:
	void GetInventorySlotNetPackage(FSlotDataNetPackage& InNetPackage);
	void GetSkillSlotNetPackage(FSlotDataNetPackage& InNetPackage);

public:
	void UpdateTargetInfo(const int64 &InPlayerID);
	void SetLockSkill(bool bCharacterLockSkill);
	int32 GetItemAndCheckGold(const FSlotTable *InTable);

public:
	UFUNCTION(Server, reliable)
	void RequestAllCharacterTeamsAttribute();

	//RPC Inventory???
////////////////////////////////////////////////////////////////////////////////////////
public:
	//???????ƶ??Ʒ
	UFUNCTION(Server, reliable)
	void ClientCallServerUpdateInventory(int32 InMoveInventoryID, int32 InMovedInvetoryID);

	//ʹ?
	UFUNCTION(Server, reliable)
	void UpdateSkillLv(int32 InUIID);

	//ʹ?
	UFUNCTION(Server, reliable)
	void Use(int32 InUIID);

	//??Ű???
	UFUNCTION(Server, reliable)
	void ReleaseSkill();

	//???
	UFUNCTION(Server, reliable)
	void Buy(int32 InSlotID);

	//??????
	UFUNCTION(Server, reliable)
	void Sell(int32 InSlotID, int32 InItemID);

	//ȡ?????
	UFUNCTION(Server, reliable)
	void CancellationOfOrder(int32 InSlotID, int32 InItemID);

	UFUNCTION(Server, reliable)
	void GoHome();

	UFUNCTION(Server, reliable)
	void StartGoHomeAnim();

	UFUNCTION(Server, reliable)
	void EndGoHomeAnim();

	UFUNCTION(Server, reliable)
	void UpdateClientByServer();

public:
	UFUNCTION(Client, reliable)
	void ServerCallClientAddGold(int32 InNewGold, const FVector& Location);

	UFUNCTION(Client, reliable)
	void ServerCallClientGameOver(bool bVictory);

	UFUNCTION(Client, reliable)
	void UpdateClientTeamByServer(ETeamType Team);

	//buf
public:
	UFUNCTION(Client, reliable)
	void ServerCallClientAddBuffs(const TArray<FBuffNetPackage>& InBuffNetPackage);

	//???֪ͨ?ͻ???
	//Inventory
protected:
	UFUNCTION(Client, reliable)
	void ServerCallClientInitInventory(const FSlotDataNetPackage& InInventorySlots);

	//??????PC
public:
	UFUNCTION(Client, reliable)
	void ServerCallClientUpdateLookPlayerInfo(const FLookPlayerInfoNetPackage& InNetPackage);

	UFUNCTION(Client, reliable)
	void ServerCallClientUpdateHideUI();

	UFUNCTION(Client, reliable)
	void ServerCallClientLockSkill(bool bCharacterLockSkill);

	//ͨ?RPC
protected:
	UFUNCTION(Client, reliable)
	void ServerCallClientUpdateSlot(int32 InID, const FSlotData& InNetSlotData);

	UFUNCTION(Client, reliable)
	void ServerCallClientStartUpdateCD(int32 InID, const FSlotData& InNetSlotData);

	UFUNCTION(Client, reliable)
	void ServerCallClientEndUpdateCD(int32 InID, const FSlotData& InNetSlotData);

public:
	UFUNCTION(Client, reliable)
	void ResponseAllCharacterTeamsAttribute(const TArray<FPlayerTeamNetPackage>& TeamNetPackage);

	UFUNCTION(Client, reliable)
	void ResponseCharacterAttribute(int32 InPlayerID, const ECharacterAttributeType Type, float InValue);
	
	UFUNCTION(Client, reliable)
	void ResponseCharacterAttributes(int64 InPlayerID, const FCharacterAttribute& InAttr);

	UFUNCTION(Client, reliable)
	void ServerCallClientUpdateKillMsg(const FKillNetPackage& KillNetPackage);

public:
	UFUNCTION(Client, reliable)
	void ServerCallClientUpdateKillInfo(const FPlayerKillInfoNetPackage &InNetPackage);

	UFUNCTION(Client, reliable)
	void ServerCallClientUpdateTeamKillInfo(int32 InFriendly,int32 InEnemy);

	void UpdateKillInfo();

	void ShowSkillLv();

	bool UseMana(const FSlotAttribute* InSlotAttribute);

	//???
protected:
	UFUNCTION(Client, reliable)
	void ServerCallClientInitSkill(const FSlotDataNetPackage& InSkillySlots);

	UFUNCTION(Client, reliable)
	void ServerCallClientUpLvSkill(const FSkillUpNetPackage& InUpNetPackage);

	UFUNCTION(Client, reliable)
	void ShowSkillUp(const TArray<int32> &InUpNetPackage);

public:
	UFUNCTION(Client, reliable)
	void ServerCallClientDie(float InDeathTime);

	UFUNCTION(Client, reliable)
	void ServerCallClientUpdateShopPos(const FVector &InLocation);

	void Reborn();

	void UpdateClient();

public:
	void GetPlayerKillInfo( FPlayerKillInfoNetPackage& InNetPackage);
	void GetBuffInfo(TArray<FBuffNetPackage> &InNetPakage);

	//???????ǰ?????????ʾ?ʾ
	bool IsSkillTip(int32 InSlotID);
	void ShowAttackTip(int32 InSlotID,bool bShow);

public:
	void AddBuff(const FSlotAttribute* InBuffAttribute, int32 InKeyID);
	void AddBuff(const FSlotAttribute* InBuffAttribute, int64 InCasterPlayerID);
	void AddSkill(FSlotAttribute* InSkillAttribute, int64 InCasterPlayerID);
		
	void CallClientAddBuff(const FSlotAttribute* InBuffAttribute);
	void UpdateSpawnPointLocation();
	bool IsScopeStore();//????????????ķ?Χ?(?ͻ??˵??

protected:
	virtual void BeginPlay() override;
	void TickData(float DeltaSeconds);

	//???
	void Buff(float DeltaSeconds);
	void Skill(float DeltaSeconds);
	void Gold(float DeltaSeconds);
	void Sale(float DeltaSeconds);
	void Recovery(float DeltaSeconds);
	void Assist(float DeltaSeconds);

	//???????????
private:
	void RecursionCreateSlot(TMap<int32, FSlotData>& InCreate, const TMap<int32, FSlotData>& InCompare);
	void GetAllSlotKeys(const TMap<int32, FSlotData>& InData, TArray<int32>& InIDs);
	void Transaction(int32 InSlotID, int32 InItemID,float Discount = 1.0f);
	void RecursivelyGetItemID(const FSlotTable *InTable,TArray<int32> &ItemIds);

protected:
	UPROPERTY()
	UDataTable* SlotTablePtr;

	UPROPERTY()
	UDataTable* SlotAttributePtr;

public:
	FORCEINLINE UPlayerDataComponent* GetPlayerData() { return PlayerData; }

private:
	TArray<FSlotTable*> CacheSlotTables;
	TArray<FSlotAttribute*> CacheSlotAttribute;
	FAssistSystem Assists;

	//Buff
	TMap<int32, FSlotAttribute> BuffSlotQueue;

private:
	float GoldTime;
	float BuffTime;
	float RecoveryTime;
	FVector BloodLocation;
	FVector ShopLocation;

	//?ס???
	bool bLockSkill;
};
