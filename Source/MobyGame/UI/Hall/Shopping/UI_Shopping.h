// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../Core/UI_CoreBase.h"
#include "UI_Shopping.generated.h"

UCLASS()
class MOBYGAME_API UUI_Shopping : public UUI_CoreBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	class UUniformGridPanel *CharacterList;

	UPROPERTY(meta = (BindWidget))
	class UCheckBox *CharacterCheck;

	UPROPERTY(meta = (BindWidget))
	class UCheckBox *GameToolCheck;

	UPROPERTY(meta = (BindWidget))
	class UUI_CharacterSkinList *SkinList;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_ShoppingElement> ShoppingElementClass;

	UPROPERTY(EditDefaultsOnly, Category = UI)
	TSubclassOf<class UUI_CharacterSkinElement> CharacterSkinElementClass;

public:
	UUI_Shopping(const FObjectInitializer& ObjectInitializer);

	void InitCharacterList();

	void InitTool();

	void InitSkin();

	virtual void NativeConstruct();

	virtual void NativeDestruct();

	FORCEINLINE void SetSelectCharInfoID(int32 NewID) { CurrentCharacterInfoID = NewID; }

private:

	void InitArrange(int32 ElementRow);

private:

	int32 CurrentCharacterInfoID;
};
