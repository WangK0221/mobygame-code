// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MobyGameArchitectureCharacter.h"
#include "../../Data/System/AssistSystem.h"
#include "MobyGameTurretsCharacter.generated.h"

/**
 * 
 */
UCLASS()
class MOBYGAME_API AMobyGameTurretsCharacter : public AMobyGameArchitectureCharacter
{
	GENERATED_BODY()
	
public:
	AMobyGameTurretsCharacter();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const;

public:
	const TArray<FAssistPlayer>& GetAssists();
	void AddAssist(const int64& InPlayerID);
	const FAssistPlayer* GetLastAssist();

protected:
	// Called every frame.
	virtual void Tick(float DeltaSeconds) override;

public:
	UPROPERTY(Replicated, BlueprintReadOnly)
	FVector2D TowersRotator;

private:
	FAssistSystem AssistSystem;
};
