// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "MobyGameCharacter.h"
#include "MobyGamePlayerCharacter.generated.h"

/**
 * 
 */
class UStaticMeshComponent;
UCLASS()
class MOBYGAME_API AMobyGamePlayerCharacter : public AMobyGameCharacter
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BaseAttrubute", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* TipComponent;

public:
	FSimpleDelegate DieDelegate;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void Tick(float DeltaSeconds)override;

public:
	bool bPressSkillKey;

public:
	AMobyGamePlayerCharacter();

	void AddExp(float InExp);

	UAnimMontage* GetCurrentSkillMontage(int32 InSillID);

	virtual void InitCharacter();

	void SkillAttack(int32 InSillID);

	UFUNCTION(NetMulticast, unreliable)
	void MultCastWidgetInfo_PlayerName(const FString &InPlayerName);

	UFUNCTION(Server, reliable)
	void CallServerInitWidgetInfo();

	virtual void Die();

	void SetSkillTip(UMaterialInterface* InMaterialInterface);
};
