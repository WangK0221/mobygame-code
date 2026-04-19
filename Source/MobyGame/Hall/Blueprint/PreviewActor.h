// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PreviewActor.generated.h"

//DECLARE_MULTICAST_DELEGATE_OneParam(FAttackDeclare,SSKill::ESkillKey)

UCLASS()
class MOBYGAME_API APrimeModules : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BaseAttrubute", meta = (AllowPrivateAccess = "true"))
	class USkeletalMeshComponent* CharacterMeshPreviewA;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BaseAttrubute", meta = (AllowPrivateAccess = "true"))
	class USkeletalMeshComponent* CharacterMeshPreviewB;

	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "BaseAttrubute", meta = (AllowPrivateAccess = "true"))
	//class UStaticMeshComponent* PedestalMesh;
public:	
	//FAttackDeclare AttackDeclare;

public:
	// Sets default values for this actor's properties
	APrimeModules();

	void InitCharacter(TArray<class USkeletalMesh*> NewMeshArray, TArray<class UClass*> NewAnimInstanceArray, TArray<class UAnimMontage*> NewMontage);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	class USkeletalMeshComponent *CreateMeshForPreview(FString NewName);

	void SetCurrentMesh(TArray<class USkeletalMesh*> NewMeshArray);

	void SetCurrentAnimaionBlueprint(TArray<class UClass*> NewAnimInstanceArray);

	void PlayBeginAnimation(TArray<class UAnimMontage*> NewMontage);

	virtual void Tick(float DeltaTime) override;

private:

	TArray<USkeletalMeshComponent*> CharacterMeshPreviews;
};
