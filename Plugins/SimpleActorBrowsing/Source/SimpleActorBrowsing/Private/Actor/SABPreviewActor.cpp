#include "Actor/SABPreviewActor.h"
#include "Components/CapsuleComponent.h"
#include "Interface/SABInterface.h"

ASABPreviewActor::ASABPreviewActor(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{
	CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComponent"));
	CapsuleComponent->InitCapsuleSize(34.0f, 88.0f);
	CapsuleComponent->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName);

	CapsuleComponent->CanCharacterStepUpOn = ECB_No;
	CapsuleComponent->SetShouldUpdatePhysicsVolume(true);
	CapsuleComponent->SetCanEverAffectNavigation(false);
	CapsuleComponent->bDynamicObstacle = true;

	RootComponent = CapsuleComponent;

	CapsuleComponent->SetCollisionProfileName(TEXT("BlockAll"));
	CapsuleComponent->OnClicked.AddDynamic(this, &ASABPreviewActor::OnClicked);
}

// Called when the game starts or when spawned
void ASABPreviewActor::BeginPlay()
{
	Super::BeginPlay();

	
}

void ASABPreviewActor::SetSABObject(UObject* InSAB)
{
	SABInterface = InSAB;
}

void ASABPreviewActor::OnClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed)
{
	if(ISABInterface *InInterface = Cast<ISABInterface>(SABInterface.Get()))
	{
		InInterface->OnResetTargetObject(this);
		InInterface->OnClickedObject();
	}
}

void ASABPreviewActor::SetPreviewMainMesh(USkeletalMesh* InSkeletalMesh)
{
	
}
