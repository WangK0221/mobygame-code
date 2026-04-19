// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../Core/MobyGameStateTable.h"
#include "../Data/System/RoomSpawPositionSystem.h"
#include "../Data/System/GameStartSystem.h"
#include "RoomGameState.generated.h"

class ACharacter;
UCLASS()
class MOBYGAME_API ARoomGameState : public AMobyGameStateTable
{
	GENERATED_BODY()

public:
	ARoomGameState();

	ACharacter* SpawnCharacter(TSubclassOf<APawn> InClass, int32 InCharacterID, int32 InSkinID = 0, int32 InUserID = 1, bool bMain = false);

	float GetMobaRoomGameTime()const;

	void StartCountDown();

	void ClearRoom();

	bool IsStartCountDown() const { return bStartCountDown; }

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty >& OutLifetimeProps) const override;

protected:
	virtual void BeginPlay() override;

	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	FRoomSpawPositionSystem RoomSpawPositionSystem;//?????
	FMobaGameStartSystem MobaGameStartSystem;//?Ϸ??ʼ

	UPROPERTY(Replicated)
	bool bStartCountDown;
};
