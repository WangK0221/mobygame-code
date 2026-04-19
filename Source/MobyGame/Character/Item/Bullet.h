// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "../../MobyGameType.h"
#include "../../Data/System/AttackTargetSystem.h"
#include "Bullet.generated.h"

class UParticleSystem;
class UParticleSystemComponent;
struct FSlotAttribute;

UCLASS()
class MOBYGAME_API ABullet : public AActor
{
	GENERATED_BODY()

	//?ײ???
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BaseAttrubute", meta = (AllowPrivateAccess = "true"))
	class UBoxComponent* BoxDamage;

	//????
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BaseAttrubute", meta = (AllowPrivateAccess = "true"))
	UParticleSystemComponent* OpenFirePoint;

	//???
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BaseAttrubute", meta = (AllowPrivateAccess = "true"))
	UParticleSystemComponent* Bullet;

	//?Ϊ???
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BaseAttrubute", meta = (AllowPrivateAccess = "true"))
	class USceneComponent* RootBullet;

	//???ƶ??????
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BaseAttrubute", meta = (AllowPrivateAccess = "true"))
	class UProjectileMovementComponent* ProjectileMovement;
	
	UPROPERTY(EditDefaultsOnly, Category = "BaseAttrubute", meta = (AllowPrivateAccess = "true"))
	TArray<UParticleSystem*> HitParticles;

	UPROPERTY(EditDefaultsOnly, Category = "BaseAttrubute", meta = (AllowPrivateAccess = "true"))
	EBulletAttackType AttackType;
public:	
	// Sets default values for this actor's properties
	ABullet();

	UParticleSystem* GetHitParticles();

	void SetBoxSize(const FVector &InSize);

	void SetSingleTarget(bool bInSingleTarget);

	void SetRelativePosition(const FVector& InPosition);

	void SetOpenFireActive(bool bActive);

	void SetCheck(bool bInCheck) { bCheck = bInCheck; }

	void SetSlotAttribute(const FSlotAttribute* InSlotAttribute);

	void SetBulletType(EBulletType InType);

	void UpdateBullet();
public:
	FORCEINLINE EBulletType GetType() {return Type;}
public:
	UFUNCTION(NetMulticast, unreliable)
	void MultCastEndOpenFireParticle();

	UFUNCTION(NetMulticast, reliable)
	void MultCastRemoveTarget(AMobyGameCharacter* InCharacter);

	UFUNCTION(NetMulticast, reliable)
	void MultCastAddTarget(AMobyGameCharacter* InCharacter);
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	void BeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	UPROPERTY()
	EBulletType Type;

	bool bCheck;
	bool bSingleTarget;
	const FSlotAttribute* SlotAttribute;

	FAttackTargetSystem AttackTargetSystem;
};
