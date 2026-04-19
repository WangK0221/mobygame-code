// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MobyGame/MobyGameState.h"
#include "MobyGame/MobyGamePlayerState.h"
#include "MobyGame/PlayerComponent/PlayerDataComponent.h"
#include "MobyGame/Character/CharacterInstance/MobyGameCharacter.h"
#include "MobyGame/PlayerComponent/PlayerDataComponent.h"
#include "EngineUtils.h"
#include "MobyGame/MobyPawn.h"
#include "MobyGame/UI/Game/Tip/UI_Tip.h"

namespace MethodUnit
{
	enum EServerCallType :uint8
	{
		INPROGRESS,
		PROGRESS_COMPLETE
	};

	FString GetCurrentCount(float NewTimeCount);

	const FSlotAttribute* GetSlotAttributeByPlayer(AMobyGamePlayerState* InPlayerState, const UAnimMontage* InMontage);
	AMobyPawn* GetPawn(UWorld* NewWorld, const int64& InPlayerID);//??????
	AMobyPawn* GetPawn(UWorld* NewWorld);						 //?ͻ??˻??
	AMobyGameState* GetGameState(UWorld* NewWorld);
	AMobyGamePlayerState* GetPlayerState(UWorld* NewWorld);
	AMobyGamePlayerState* GetPlayerState(UWorld* NewWorld, const int64& InPlayerID);//????????ʽ
	const FCharacterTable* GetCharacterTableByCharacterID(UWorld* NewWorld, int32 InCharacterID);
	FCharacterAttribute* GetCharacterAttributeByPlayerID(UWorld* NewWorld, int64 InPlayerID);
	const FCharacterTable* GetCharacterTableByPlayerID(UWorld* NewWorld, int64 InPlayerID);

	int32 GetCharacterID(UWorld* NewWorld, int64 InPlayerID);

	bool IsPlayer(UWorld* NewWorld, int64 InPlayerID);

	AMobyGameCharacter* GetGameCharacterForce(UWorld* NewWorld, const int64& InPlayerID);

	//ֻ??ڷ???
	template<class T>
	void ServerCallAllPlayerController(UWorld* NewWorld, TFunction<EServerCallType(T*)> InImplement);

	template<class T>
	void ServerCallAllPlayerState(UWorld* NewWorld, TFunction<EServerCallType(T*)> InImplement);

	void ServerCallAllPlayerData(UWorld* NewWorld, TFunction<EServerCallType(const UPlayerDataComponent*)> InImplement);

	template<class T>
	void ServerCallAllPlayer(UWorld* NewWorld, TFunction<EServerCallType(T*)> InImplement);

	//???Ѱ????
	template<class T>
	void ServerCallAllCharacterAI(UWorld* NewWorld, TFunction<EServerCallType(T*)> InImplement);

	//???Ѱ????
	template<class T>
	void ServerCallAllCharacter(UWorld* NewWorld, TFunction<EServerCallType(T*)> InImplement);

	//template<class T>
	//T* FindeTargetInRange(UWorld* NewWorld, float InRange, T* Owner, bool bFriendly);

	bool GetAttributeDescription(UWorld* NewWorld, int32 InID, FText& OutString);
	bool GetBaseAttributeDescription(const FSlotAttribute* InAttribute, FText& OutString);

	void RegisterSlotAttribute(AMobyGamePlayerState* InPlayerState, FSlotAttribute& InSlotAttribute);

	//UI ???
	void TipRegistration(UUI_Tip* Tip, const FSlotAttribute* InSlotAttribute);

	bool SlotAttributeValueToDescription(const FSlotAttributeValue* InValue, FText& OutString, const FText& ColorTag, const FText& DescriptiveTag);

	template<class T>
	T* FindeTargetInRange(UWorld* NewWorld, float InRange, T* Owner, bool bFriendly)
	{
		//???
		T* Instance = NULL;
		if (!NewWorld || !Owner || InRange == 0.f)
		{
			return Instance;
		}

		//???????
		auto CheckTeamType = [&](T* InCharacter)->bool
		{
			if (bFriendly)
			{
				return InCharacter->GetTeam() == Owner->GetTeam();
			}

			return InCharacter->GetTeam() != Owner->GetTeam();
		};

		//??Χ??
		TArray<AActor*> OutActors;
		UGameplayStatics::GetAllActorsOfClass(NewWorld, T::StaticClass(), OutActors);

		//Ѱ???????
		float TmpDistance = 999999.f;
		for (auto& Tmp : OutActors)
		{
			if (Tmp != Owner)
			{
				if (T* InCharacter = Cast<T>(Tmp))
				{
					if (!InCharacter->IsDie())
					{
						//??鲻һ?
						if (CheckTeamType(InCharacter))
						{
							float Distance = FVector::Dist(InCharacter->GetActorLocation(), Owner->GetActorLocation());
							if (Distance < TmpDistance)
							{
								TmpDistance = Distance;
								if (TmpDistance <= InRange)
								{
									Instance = InCharacter;
								}
							}
						}
					}
				}
			}
		}

		return Instance;
	}
};
