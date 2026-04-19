// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "RoomPawn.generated.h"

UCLASS()
class MOBYGAME_API ARoomPawn : public APawn
{
	GENERATED_BODY()

	UPROPERTY()
	USceneComponent* RoomRoot;

public:
	// Sets default values for this pawn's properties
	ARoomPawn();

	void RegistrationPlayer();

	UFUNCTION(server, reliable)
	void RegistrationPlayerOnServer(const FNetUserInfo &InUserInfo);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

public:
	FORCEINLINE int32 GetUserID() const { return UserID; }

protected:
	int32 UserID;//????????
};
