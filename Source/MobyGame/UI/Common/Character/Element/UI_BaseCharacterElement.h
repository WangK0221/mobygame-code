// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../../Core/UI_CoreBase.h"
#include "UI_BaseCharacterElement.generated.h"

UCLASS()
class MOBYGAME_API UUI_BaseCharacterElement : public UUI_CoreBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	class UButton *ClickedButton;

	UPROPERTY(meta = (BindWidget))
	class UImage *CharacterImage;

public:
	UUI_BaseCharacterElement(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct();

public:

	//ģ????
	template<class T>
	void UpdateSkin()
	{
		if (GetParents<T>())
		{
			GetParents<T>()->SetSelectCharInfoID(CharacterInfoID);

			if (CharacterInfoID != INDEX_NONE && CharacterSkinID == INDEX_NONE)
			{
				GetParents<T>()->InitSkin();
			}
		}
	}

public:
	FORCEINLINE void SetCharacterID(int32 NewID) { CharacterInfoID = NewID; }
	FORCEINLINE void SetSkinID(int32 NewID) { CharacterSkinID = NewID; }
	void SetImageByTexture2D(UTexture2D* NewTexture);

	UFUNCTION()
	virtual void ClickedIt(){}

protected:

	int32 CharacterInfoID;
	int32 CharacterSkinID;
	
	
};
