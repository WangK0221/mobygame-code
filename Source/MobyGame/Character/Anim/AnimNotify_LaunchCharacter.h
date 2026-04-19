// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AnimNotify_LaunchCharacter.generated.h"

/**
 * 
 */
UCLASS()
class MOBYGAME_API UAnimNotify_LaunchCharacter : public UAnimNotify
{
	GENERATED_BODY()

public:
	UAnimNotify_LaunchCharacter();

	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
	
	//???
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AnimNotify", meta = (ExposeOnSpawn = true))
	float LaunchValue;
};
