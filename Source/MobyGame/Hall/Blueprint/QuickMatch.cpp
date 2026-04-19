// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "QuickMatch.h"
#include "../MobaGameHallPlayerController.h"

// Sets default values
AQuickMatch::AQuickMatch()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AQuickMatch::BeginPlay()
{
	Super::BeginPlay();

	OnBeginCursorOver.AddDynamic(this, &AQuickMatch::BeginCursorOverActor);
	OnEndCursorOver.AddDynamic(this, &AQuickMatch::EndCursorOverActor);
	OnReleased.AddDynamic(this, &AQuickMatch::CursorReleasedActor);
}

void AQuickMatch::CursorReleasedActor(AActor* TouchedActor, FKey ButtonReleased)
{
	if (Cast<AMobaGameHallPlayerController>(GetWorld()->GetFirstPlayerController()))
	{
		Cast<AMobaGameHallPlayerController>(GetWorld()->GetFirstPlayerController())->QuickMatchDelegate.ExecuteIfBound();
	}
}

void AQuickMatch::BeginCursorOverActor(AActor* TouchedActor)
{

}

void AQuickMatch::EndCursorOverActor(AActor* TouchedActor)
{

}

// Called every frame
void AQuickMatch::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

