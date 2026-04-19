// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../Element/UI_BaseCharacterElement.h"
#include "UI_CharacterSkinElement.generated.h"

UCLASS()
class MOBYGAME_API UUI_CharacterSkinElement : public UUI_BaseCharacterElement
{
	GENERATED_BODY()

	UPROPERTY(meta = (BindWidget))
	class UBorder *WidgetBorder;

public:
	UUI_CharacterSkinElement(const FObjectInitializer& ObjectInitializer);

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime)override;

	UFUNCTION(BlueprintCallable, Category = "Event")
	void SetCharacterSkinList(UUI_CharacterSkinList *NewSkinUI);

	virtual void ClickedIt();


	FORCEINLINE void SetPriceAndMoney(int32 NewPrice, int32 NewMoney) { Price = NewPrice; Money = NewMoney; }
private:

	int32 Price;
	int32 Money;

	TWeakObjectPtr<class UUI_CharacterSkinList> CharacterSkinList;
};
