// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Tickable.h"
#include "MobyNetDataStruct.h"
#include "MobyGameType.h"
#if WITH_EDITOR
#include "Robot/MobaNetRobot.h"
#endif
#include "MobyGameInstance.generated.h"

class FSimpleNetManage;
/**
 * 
 */

UCLASS()
class MOBYGAME_API UMobyGameInstance : public UGameInstance, public FTickableGameObject
{
	GENERATED_BODY()

	friend class ARoomGameMode;
public:
	UMobyGameInstance();

#if WITH_EDITOR
	void SimulateLinkServer();
	void TickSimulateLink(float DeltaTime);
#endif
	/** virtual function to allow custom GameInstances an opportunity to set up what it needs */
	virtual void Init();

	virtual void Tick(float DeltaTime);

	virtual TStatId GetStatId() const;

	/** virtual function to allow custom GameInstances an opportunity to do cleanup when shutting down */
	virtual void Shutdown();

	void CloseNet();

	FSimpleNetManage* CreateClient();

	FSimpleNetManage *LinkServer(const FString& InIP = TEXT(""), uint32 InPort = 0);

	bool IsDSServerMap()const;

	//????㹻????????һ??ͼ(Room->gameMap)
	bool IsAllowToNextMap() const;

	FSimpleNetManage* GetClient()const;
	FNetUserInfo& GetUserInfo();

	void SetMatchingRules(EMobaMatchingRules InMatchingRules) { MatchingRules = InMatchingRules; }

	void SetRoomID(const FGuid& InRoomID) { RoomID = InRoomID; }
	void ClearRoomID();

	const FMobaTeamInfo* FindMobaTeamInfoByPlayerID(int32 InPlayerID) const;
	FGuid GetRoomID() const { return RoomID; }

	bool IsDSClientValid() const;
	bool IsUserDatainitialized() const;
	bool IsAllowTeams() const;
	bool IsAllowCharacterTeams() const;

	//?Ͷ?????й?
public:
	void AddUserToTeamInfo(const FNetUserInfo &InUserInfo);
	FMobaTeamInfo* FindMobaTeamInfo(int32 InUserID);
	void ClearTeamInfo();

protected:
	FSimpleNetManage* Client;//?????? ->??????????
	FNetUserInfo UserInfo;//????? ֻ??ͻ???

	TMap<int32, FMobaTeamInfo> TeamInfo;//???ڷ???ͻ??˵????յ?

#if WITH_EDITOR
	FMobaNetRobot MobaNetRobot;//????oom ->DS????
#endif

	FGuid RoomID;
	EMobaMatchingRules MatchingRules;//????????
};
