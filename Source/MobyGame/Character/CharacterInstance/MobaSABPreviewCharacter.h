// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Actor/SABPreviewCharacter.h"
#include "MobaSABPreviewCharacter.generated.h"

//ֻΪ??չ??ж?
UCLASS()
class MOBYGAME_API AMobaSABPreviewCharacter : public ASABPreviewCharacter
{
	GENERATED_BODY()
	
public:
	AMobaSABPreviewCharacter(const FObjectInitializer& ObjectInitializer);

public:
	UPROPERTY()
	int32 CharacterID;

	UPROPERTY()
	int32 UserID;

	UPROPERTY()
	int32 SkinID;
};
