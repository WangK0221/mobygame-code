//Copyright (C) RenZhai.2022.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SABPreviewActor.generated.h"

class UCapsuleComponent;

UCLASS()
class SIMPLEACTORBROWSING_API ASABPreviewActor : public AActor
{
	GENERATED_BODY()

	UPROPERTY(Category = Character, VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCapsuleComponent> CapsuleComponent;
public:
	ASABPreviewActor(const FObjectInitializer& ObjectInitializer);

	void SetSABObject(UObject*InSAB);

	UFUNCTION()
	virtual void OnClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed);

	UFUNCTION()
	virtual void SetPreviewMainMesh(USkeletalMesh *InSkeletalMesh);

public:
	UCapsuleComponent *GetCapsuleComponent()const { return CapsuleComponent; }
protected:
	virtual void BeginPlay() override;

private:
	TWeakObjectPtr<UObject> SABInterface;

protected:
};