// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "../../MobyGameType.h"
#include "../../Table/CharacterAttribute.h"
#include "MobyGameCharacter.generated.h"

class UWidgetComponent;
class UArrowComponent;
class ABullet;

UCLASS(Blueprintable)//client 
class AMobyGameCharacter : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BaseAttrubute", meta = (AllowPrivateAccess = "true"))
	UWidgetComponent* Widget;

	//????
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BaseAttrubute", meta = (AllowPrivateAccess = "true"))
	UArrowComponent* OpenFriePoint;

protected:
	virtual void GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const override;

public:
	AMobyGameCharacter();

	void AddBuff(const FSlotAttribute* SlotData,int64 InPlayerID);

	void NormalAttack(TWeakObjectPtr<AMobyGameCharacter> InTarget);

	void RegisterCharacter(const int64& InPlayerID, int32 CharacterID);

	UFUNCTION()
	virtual void InitCharacter();

	void InitWidgetInfo();

	void AddCurrentBullet(ABullet *InInstance);

	void CallBulletEndOpenFire();

	UFUNCTION(NetMulticast, unreliable)
	void MultCastRegisterCharacter(const int64& InPlayerID);

	UFUNCTION(NetMulticast, unreliable)
	void MultCastHitParticle(const FVector &InHitLocation,UParticleSystem *InParInstance);

	UFUNCTION(NetMulticast, unreliable)
	void MultCastPlayerAnimMontage(UAnimMontage* InAnimMontage, float InPlayRate = 1.0f, FName StartSectionName = NAME_None);
	
	UFUNCTION(NetMulticast, unreliable)
	void MultCastPlayerStopAnimMontage();

	UFUNCTION(NetMulticast, unreliable)
	void MultCastWidgetInfo(float InHPPercentage,float InManaPercentage);

	UFUNCTION(NetMulticast, unreliable)
	void MultCastReborn();

	UFUNCTION(NetMulticast, unreliable)
	void SetClientWidgetVisibility(bool bVisibility);

	UFUNCTION(NetMulticast, reliable)
	void ServerCallClientTakeDamage(bool bDie);

	void SetWidgetVisibility(bool bVisibility);

	void UpdateTeamColorAndHealth();

	FVector GoHome();

	FCharacterAttribute* GetCharacterAttribute();

	virtual void Die();

	virtual void Hurt(bool bDie);

	bool IsDie();

	void SetTeam(ETeamType InTeamType);
	void SetCharacterType(ECharacterType InCharacterType);

	void ResetSpeed(float InSpeed);

	FVector GetFireLocation();
	FRotator GetFireRotator();

	void LockRot(bool bInLockRot);
	void ResetCurrentRot();

	void SetNewHealth(float InHP);
	void SetNewMana(float InMP);
	void SetNewLv(float InLv);

	void SetVertigo(bool bSet);
	void SetSilent(bool bSet);
	void SetLimit(bool bSet);

	FVector GetHomePoint();

public:
	class AMobyGamePlayerState *GetPlayerState();

	FORCEINLINE int64 GetPlayerID() { return PlayerID; }
	FORCEINLINE ETeamType GetTeam() { return TeamType; }
	FORCEINLINE ECharacterType GetCharacterType() { return CharacterType; }
	FORCEINLINE UArrowComponent* GetFirePoint() const { return OpenFriePoint; }
	FORCEINLINE UWidgetComponent* GetWidget() const { return Widget; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason);

	// Called every frame.
	virtual void Tick(float DeltaSeconds) override;

	virtual float TakeDamage(float Damage, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

private:
	bool bAttacking;
	uint8 AttackCount;
	int64 PlayerID;

	bool bLockRot;
	FRotator CurrentRot;

private:
	UPROPERTY(Replicated);
	ETeamType TeamType;
	ECharacterType CharacterType;

	TArray<TWeakObjectPtr<ABullet>> BulletWeakPtrs;
};

