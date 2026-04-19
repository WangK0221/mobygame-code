// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "PlayerDataComponent.h"
#include "Net/UnrealNetwork.h"
#include "ThreadManage.h"
#include "MobyGame/MobyPawn.h"
#include "MobyGame/Character/CharacterInstance/MobyGamePlayerCharacter.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"

// Sets default values for this component's properties
UPlayerDataComponent::UPlayerDataComponent()
{
	Team = ETeamType::TEAM_INVALID;
	Gold = 500;
	Kill = 0;
	Killed = 0;
	Assists = 0;
	KillDogFace = 0;
	SkillPoint = 0;

	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	SetIsReplicatedByDefault(true);
	// ...

	//????ʵ?
	SlotAttributes = MakeShareable(new FSlotAttribute_Interior());
}

void UPlayerDataComponent::GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME_CONDITION(UPlayerDataComponent,Gold,COND_OwnerOnly);
	DOREPLIFETIME_CONDITION(UPlayerDataComponent,Team, COND_OwnerOnly);
	//DOREPLIFETIME_CONDITION(UPlayerDataComponent,Team, COND_InitialOnly);
	//DOREPLIFETIME_CONDITION(UPlayerDataComponent, PlayerID, COND_InitialOnly);
}

// Called when the game starts
void UPlayerDataComponent::BeginPlay()
{
	Super::BeginPlay();

}

// Called every frame
void UPlayerDataComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UPlayerDataComponent::OnRep_Team(const ETeamType& OldValue)
{
	
}
