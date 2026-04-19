// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/Widget.h"
#include "FilmstripType.generated.h"

UENUM(BlueprintType)
enum class FFilmstripPlayType :uint8
{
	FILMSTRIPPLAY_DEFAULT UMETA(DisplayName = "Default"),
	FILMSTRIPPLAY_SURROUND UMETA(DisplayName = "Surround"),
	FILMSTRIPPLAY_MAX
};

USTRUCT(BlueprintType)
struct SIMPLEFILMSTRIP_API FFilmstripLinkInfo
{
	GENERATED_USTRUCT_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Filmstrip)
	UObject* Texture;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Filmstrip)
	FString Link;
};
