#include "Actor/SABPreviewCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Interface/SABInterface.h"

ASABPreviewCharacter::ASABPreviewCharacter(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	if (GetCapsuleComponent())
	{
		GetCapsuleComponent()->SetCollisionProfileName(TEXT("BlockAll"));
		GetCapsuleComponent()->OnClicked.AddDynamic(this, &ASABPreviewCharacter::OnClicked);
	}
}

// Called when the game starts or when spawned
void ASABPreviewCharacter::BeginPlay()
{
	Super::BeginPlay();

	
}

void ASABPreviewCharacter::SetSABObject(UObject* InSAB)
{
	SABInterface = InSAB;
}

void ASABPreviewCharacter::OnClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed)
{
	if(ISABInterface *InInterface = Cast<ISABInterface>(SABInterface.Get()))
	{
		InInterface->OnResetTargetObject(this);
		InInterface->OnClickedObject();
	}
}

void ASABPreviewCharacter::SetPreviewMainMesh(USkeletalMesh* InSkeletalMesh)
{
	if (GetMesh())
	{
		GetMesh()->SetSkeletalMesh(InSkeletalMesh);
	}
}
