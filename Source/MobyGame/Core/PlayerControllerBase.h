//Copyright (C) RenZhai.2022.All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PlayerControllerBase.generated.h"

class UUI_SimplePopup;

UCLASS()
class APlayerControllerBase: public APlayerController
{
	GENERATED_BODY()

public:
	APlayerControllerBase();

	void CreateWindows(const FText &InButtonName,const FText& InButtonContent,uint8 InProtocol);

protected:
	UFUNCTION()
	void OnSureButtonClicked(uint8 InProtocol);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	UPROPERTY()
	TSubclassOf<UUI_SimplePopup> SimplePopupClass;
};
