// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "../MobyGameType.h"
#include "../Table/SlotAttribute.h"
#include "../Data/MisData.h"
#include "PlayerDataComponent.generated.h"

class UDataTable;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MOBYGAME_API UPlayerDataComponent : public UActorComponent
{
	GENERATED_BODY()

	friend class AMobyGamePlayerState;
public:
	// Sets default values for this component's properties
	UPlayerDataComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

protected:
	virtual void GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(Replicated,EditDefaultsOnly, Category = "Player data", ReplicatedUsing = OnRep_Team)
	ETeamType Team;

	UPROPERTY(Replicated,EditDefaultsOnly, Category = "Player data")
	int32 Gold;

	UPROPERTY(EditDefaultsOnly, Category = "Player data")
	int32 Kill;

	UPROPERTY(EditDefaultsOnly, Category = "Player data")
	int32 Killed;

	UPROPERTY(EditDefaultsOnly, Category = "Player data")
	int32 Assists;

	UPROPERTY(EditDefaultsOnly, Category = "Player data")
	int32 KillDogFace;

	UPROPERTY(EditDefaultsOnly, Category = "Player data")
	int32 SkillPoint;

	UPROPERTY(EditDefaultsOnly, Category = "Player data")
	TMap<int32, FSlotData> InventorySlots; //TMap

	UPROPERTY(EditDefaultsOnly, Category = "Player data")
	TMap<int32, FSlotData> SkillSlots; //TMap??

public:
	UFUNCTION()
	virtual void OnRep_Team(const ETeamType& OldValue);

private:

	TSharedPtr<FSlotAttribute_Interior> SlotAttributes;

	//???ר???㼼? ?Ʒ װ?? ??
	TMap<int32, FSlotData*> SkillSlotQueue;

	//???ר?????? ??? ?Ʒ װ?? ??
	TMap<int32, FSlotData*> SellSlotQueue;
};
