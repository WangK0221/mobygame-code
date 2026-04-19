// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "MobyPawn.h"
#include "Character/CharacterInstance/MobyGamePlayerCharacter.h"
#include "UObject/ConstructorHelpers.h"
#include "Camera/CameraComponent.h"
#include "Components/DecalComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Materials/Material.h"
#include "Engine/World.h"
//#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "Common/MethodUnit.h"
#include "Character/AI/AIController/Core/MobyGameAIController.h"
#include "MobyGamePlayerState.h"
#include "PlayerComponent/PlayerDataComponent.h"
#include "ThreadManage.h"
#include "Actor/DrawText.h"
#include "SimpleDrawText.h"
#include "MobyGamePlayerController.h"
#include "MobyGameInstance.h"

void AMobyPawn::SkillAttack(int32 InSillID)
{
	if (MobyGameCharacter)
	{
		MobyGameCharacter->SkillAttack(InSillID);
	}
}

void AMobyPawn::ServerCallClientSpawnDrawText_Implementation(const FVector& Location,float Value, float Percentage, const FLinearColor& Color)
{
	FSimpleDrawTextModule& DrawTextModule = FModuleManager::GetModuleChecked<FSimpleDrawTextModule>("SimpleDrawText");
	if (ADrawText* InDrawText = GetWorld()->SpawnActor<ADrawText>(DrawTextModule.GetDrawTextClass(), Location, FRotator::ZeroRotator))
	{
		FString DrawTextString;
		if (Value > 0)
		{
			DrawTextString = FString::Printf(TEXT("- %.2f"), Value);
		}
		else
		{
			DrawTextString = FString::Printf(TEXT("+ %.2f"), Value);
		}

		InDrawText->SetTextBlock(DrawTextString,Color, Percentage);
	}
}

void AMobyPawn::ServerCallClientSpawnDrawGoldText_Implementation(const FVector& Location, int32 Value, float Percentage, const FLinearColor& Color)
{
	FSimpleDrawTextModule& DrawTextModule = FModuleManager::GetModuleChecked<FSimpleDrawTextModule>("SimpleDrawText");
	if (ADrawText* InDrawText = GetWorld()->SpawnActor<ADrawText>(DrawTextModule.GetDrawTextClass(), Location, FRotator::ZeroRotator))
	{
		FString DrawTextString = FString::Printf(TEXT("+ %d"), Value);
		InDrawText->SetTextBlock(
			DrawTextString,
			Color,
			Percentage, 
			EInfoAnimType::TYPE_DEFAULT,
			0);
	}
}

void AMobyPawn::ServerCallClientSetPawnLocation_Implementation(const FVector& InLocation)
{
	SetActorLocation(InLocation);
}

// Sets default values
AMobyPawn::AMobyPawn()
{
	//?ᵼ????
	//static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/TopDownCPP/Blueprints/TopDownCharacter"));
	//if (PlayerPawnBPClass.Class != NULL)
	//{
	//	DefaultPawnClass = PlayerPawnBPClass.Class;
	//}

	// Don't rotate character to camera direction
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	RootBox = CreateDefaultSubobject<UBoxComponent>(TEXT("RootBox"));
	RootComponent = RootBox;

	// Create a camera boom...
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->SetUsingAbsoluteRotation(true); // Don't want arm to rotate when character does
	CameraBoom->TargetArmLength = 800.f;
	CameraBoom->SetRelativeRotation(FRotator(-60.f, 0.f, 0.f));
	CameraBoom->bDoCollisionTest = false; // Don't want to pull camera in when it collides with level

	// Create a camera...
	TopDownCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));
	TopDownCameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	TopDownCameraComponent->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// Create a decal in the world to show the cursor's location
	CursorToWorld = CreateDefaultSubobject<UDecalComponent>("CursorToWorld");
	CursorToWorld->SetupAttachment(RootComponent);
	static ConstructorHelpers::FObjectFinder<UMaterial> DecalMaterialAsset(TEXT("Material'/Game/TopDownCPP/Blueprints/M_Cursor_Decal.M_Cursor_Decal'"));
	if (DecalMaterialAsset.Succeeded())
	{
		CursorToWorld->SetDecalMaterial(DecalMaterialAsset.Object);
	}
	CursorToWorld->DecalSize = FVector(16.0f, 32.0f, 32.0f);
	CursorToWorld->SetRelativeRotation(FRotator(90.0f, 0.0f, 0.0f).Quaternion());

	// Activate ticking in order to update the cursor every frame.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	bPresSpaceBar = false;
	PosTime = 0.f;
}


// Called when the game starts or when spawned
void AMobyPawn::BeginPlay()
{
	Super::BeginPlay();

	if (GetLocalRole() == ROLE_AutonomousProxy)
	{
		if (UMobyGameInstance *InGameInstance = GetWorld()->GetGameInstance<UMobyGameInstance>())
		{
			RegisterPlayer(InGameInstance->GetUserInfo().UserID);
		}
	}
}

void AMobyPawn::ServerCallSetMobyGameCharacter_Implementation(AMobyGamePlayerCharacter* InMobyGameCharacter)
{
	MobyGameCharacter = InMobyGameCharacter;

	if (MobyGameCharacter)
	{
		SetActorLocation(MobyGameCharacter->GetActorLocation());
	}
}

void AMobyPawn::RegisterPlayer_Implementation(int32 InPlayerID)
{
	if (AMobyGameGameMode *InGameMode = GetWorld()->GetAuthGameMode<AMobyGameGameMode>())
	{
		if (AMobyGamePlayerController *InPlayerControls = GetController<AMobyGamePlayerController>())
		{
			InGameMode->PlayerLogin(InPlayerControls, InPlayerID);
		}	
	}
}

int64 AMobyPawn::GetPlayerID()
{
	return GetPlayerState()->GetPlayerId();
}

const UPlayerDataComponent* AMobyPawn::GetPlayerData()
{
	return GetPlayerState()->GetPlayerData();
}

AMobyGamePlayerState* AMobyPawn::GetPlayerState()
{
	return GetController()->GetPlayerState<AMobyGamePlayerState>();
}

void AMobyPawn::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	if (GetLocalRole() == ROLE_Authority)
	{
		if (MobyGameCharacter)
		{
			MobyGameCharacter->Destroy();
			MobyGameCharacter = NULL;
		}
	}
}

// Called every frame
void AMobyPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (GetLocalRole() == ROLE_AutonomousProxy)
	{
		PosTime += DeltaTime;
		if (PosTime >= 2.f)
		{
			PosTime = 0.f;
			CallServerClientViewportPostion(GetActorLocation());
		}

		if (CursorToWorld != nullptr)
		{
			if (APlayerController* PC = Cast<APlayerController>(GetController()))
			{
				FHitResult TraceHitResult;
				PC->GetHitResultUnderCursor(ECC_Visibility, true, TraceHitResult);
				FVector CursorFV = TraceHitResult.ImpactNormal;
				FRotator CursorR = CursorFV.Rotation();
				CursorToWorld->SetWorldLocation(TraceHitResult.Location);
				CursorToWorld->SetWorldRotation(CursorR);
			}
		}

		if (bPresSpaceBar)
		{
			SetActorLocation(GetCharacterLocation());
		}
	}
}

// Called to bind functionality to input
void AMobyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	InputComponent->BindAction("SpaceBar", IE_Pressed, this, &AMobyPawn::PressSpaceBar);
	InputComponent->BindAction("SpaceBar", IE_Released, this, &AMobyPawn::ReleaseSpaceBar);
}

FVector AMobyPawn::GetCharacterLocation()
{
	if (MobyGameCharacter)
	{
		return MobyGameCharacter->GetActorLocation();
	}

	return FVector::ZeroVector;
}

void AMobyPawn::PressSpaceBar()
{
	bPresSpaceBar = true;
}

void AMobyPawn::ReleaseSpaceBar()
{
	bPresSpaceBar = false;
}

void AMobyPawn::CallServerClientViewportPostion_Implementation(const FVector& InNewPos)
{
	SetActorLocation(InNewPos);
}

void AMobyPawn::CharacterMoveToTargetAttackOnServer_Implementation(const FVector& DirectionLocation, const APawn* InPawn)
{
	if (AMobyGameCharacter *InTarget = Cast<AMobyGameCharacter>(const_cast<APawn*>(InPawn)))
	{
		if (MobyGameCharacter->GetTeam() != InTarget->GetTeam())//???ж?
		{
			if (AMobyGameAIController* AGAIController = Cast<AMobyGameAIController>(MobyGameCharacter->GetController()))
			{
				AGAIController->SetTargetForce(InTarget);
			}
		}
	}
}

//bool AMobyPawn::CharacterMoveToTargetAttackOnServer_Validate(const FVector& DirectionLocation, const APawn* InPawn)
//{
//	return InPawn != NULL && InPawn != MobyGameCharacter;
//}

void AMobyPawn::CharacterMoveToOnServer_Implementation(const FVector& DirectionLocation)
{	
	if (MobyGameCharacter)
	{
		float const Distance = FVector::Dist(DirectionLocation, MobyGameCharacter->GetActorLocation());

		// We need to issue move command only if far enough in order for walk animation to play correctly
		if ((Distance > 120.0f))
		{
			if (AMobyGameAIController* AGAIController = Cast<AMobyGameAIController>(MobyGameCharacter->GetController()))
			{
				AGAIController->SimpleMoveToLocation(DirectionLocation);
			}
		}
	}
}
