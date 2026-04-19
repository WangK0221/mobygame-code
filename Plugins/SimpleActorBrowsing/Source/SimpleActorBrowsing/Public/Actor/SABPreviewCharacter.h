//Copyright (C) RenZhai.2022.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SABPreviewCharacter.generated.h"

class UCapsuleComponent;

UCLASS()
class SIMPLEACTORBROWSING_API ASABPreviewCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ASABPreviewCharacter(const FObjectInitializer& ObjectInitializer);

	void SetSABObject(UObject*InSAB);

	UFUNCTION()
	virtual void OnClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed);

	UFUNCTION()
	void SetPreviewMainMesh(USkeletalMesh *InSkeletalMesh);

protected:
	virtual void BeginPlay() override;

private:
	TWeakObjectPtr<UObject> SABInterface;
};