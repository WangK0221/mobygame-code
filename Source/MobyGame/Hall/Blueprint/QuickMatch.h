// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
//#include "InteractiveInstance.h"
#include "QuickMatch.generated.h"

UCLASS()
class MOBYGAME_API AQuickMatch : public AActor//, public IInteractiveInstance
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AQuickMatch();

	UFUNCTION()
	virtual void CursorReleasedActor(AActor* TouchedActor, FKey ButtonReleased);
	UFUNCTION()
	virtual void BeginCursorOverActor(AActor* TouchedActor);
	UFUNCTION()
	virtual void EndCursorOverActor(AActor* TouchedActor);
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
