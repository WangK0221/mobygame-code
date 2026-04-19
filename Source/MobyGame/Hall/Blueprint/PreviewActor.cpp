// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "PreviewActor.h"
#include "Components/CapsuleComponent.h"
#include "Engine/CollisionProfile.h"
#include "Components/ArrowComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Animation/AnimMontage.h"
//#include "Components/StaticMeshComponent.h"


// Sets default values
APrimeModules::APrimeModules()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//??Ԥ?Scanning
	if (GetCapsuleComponent())
	{
		GetCapsuleComponent()->SetCollisionProfileName("PreviewActor");
	}

	CharacterMeshPreviewA = CreateMeshForPreview(TEXT("MeshA"));
	CharacterMeshPreviewB = CreateMeshForPreview(TEXT("MeshB"));

	//PedestalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PedestalMeshInstance"));
	//PedestalMesh->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);

	if (GetMesh())
		CharacterMeshPreviews.Add(GetMesh());
	
	CharacterMeshPreviews.Add(CharacterMeshPreviewA);
	CharacterMeshPreviews.Add(CharacterMeshPreviewB);

	for (USkeletalMeshComponent *m_SkeletalMesh: CharacterMeshPreviews)
	{
		m_SkeletalMesh->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
		m_SkeletalMesh->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
	}
}

void APrimeModules::InitCharacter(TArray<class USkeletalMesh*> NewMeshArray, TArray<class UClass*> NewAnimInstanceArray, TArray<class UAnimMontage*> NewMontage)
{
	SetCurrentMesh(NewMeshArray);

	SetCurrentAnimaionBlueprint(NewAnimInstanceArray);

	PlayBeginAnimation(NewMontage);
}

void APrimeModules::SetCurrentMesh(TArray<USkeletalMesh*> NewMeshArray)
{
	for (int32 i = 0; i < NewMeshArray.Num();i++)
	{
		if (i < CharacterMeshPreviews.Num())
		{
			CharacterMeshPreviews[i]->SetSkeletalMesh(NewMeshArray[i]);
		}
	}
}

void APrimeModules::SetCurrentAnimaionBlueprint(TArray<UClass*> NewAnimInstanceArray)
{
	for (int32 i = 0; i < NewAnimInstanceArray.Num(); i++)
	{
		if (i < CharacterMeshPreviews.Num())
		{
			CharacterMeshPreviews[i]->SetAnimInstanceClass(NewAnimInstanceArray[i]);
		}
	}
}

void APrimeModules::PlayBeginAnimation(TArray<UAnimMontage*> NewMontage)
{
	if (NewMontage.Num())
	{
		int32 RandInt = FMath::RandRange(0, NewMontage.Num() - 1);

		for (int32 i = 0; i < NewMontage.Num(); i++)
		{
			if (i < CharacterMeshPreviews.Num() && CharacterMeshPreviews[i]->GetAnimInstance())
			{
				CharacterMeshPreviews[i]->GetAnimInstance()->Montage_Play(NewMontage[RandInt]);
			}
		}
	}
}

// Called when the game starts or when spawned
void APrimeModules::BeginPlay()
{
	Super::BeginPlay();
	
}

USkeletalMeshComponent *APrimeModules::CreateMeshForPreview(FString NewName)
{
	USkeletalMeshComponent *Mesh_Inst = CreateOptionalDefaultSubobject<USkeletalMeshComponent>(*NewName);
	if (Mesh_Inst)
	{
		Mesh_Inst->AlwaysLoadOnClient = true;
		Mesh_Inst->AlwaysLoadOnServer = true;
		Mesh_Inst->bOwnerNoSee = false;
		Mesh_Inst->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPose;
		Mesh_Inst->bCastDynamicShadow = true;
		Mesh_Inst->bAffectDynamicIndirectLighting = true;
		Mesh_Inst->PrimaryComponentTick.TickGroup = TG_PrePhysics;
		Mesh_Inst->SetupAttachment(GetCapsuleComponent());
		static FName MeshCollisionProfileName(TEXT("CharacterMesh"));
		Mesh_Inst->SetCollisionProfileName(MeshCollisionProfileName);
		Mesh_Inst->SetCanEverAffectNavigation(false);
	}
	return Mesh_Inst;
}

// Called every frame
void APrimeModules::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

