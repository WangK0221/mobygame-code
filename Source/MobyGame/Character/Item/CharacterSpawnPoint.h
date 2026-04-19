// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/TargetPoint.h"
#include "../../MobyGameType.h"
#include "CharacterSpawnPoint.generated.h"

/**
 * 
 */
UCLASS()
class MOBYGAME_API ACharacterSpawnPoint : public ATargetPoint
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CharacterType")
	ETeamType Type;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CharacterType")
	ECharacterType CharacterType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CharacterType")
	ERoadType RoadType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CharacterType")
	float SpawnTime;
public:
	ACharacterSpawnPoint();

	FORCEINLINE float GetSpawnTime() const { return SpawnTime; }
	FORCEINLINE ERoadType GetRoadType() const { return RoadType; }
	FORCEINLINE ETeamType GetType() const { return Type; }
	FORCEINLINE ECharacterType GetCharacterType() const { return CharacterType; }

};
