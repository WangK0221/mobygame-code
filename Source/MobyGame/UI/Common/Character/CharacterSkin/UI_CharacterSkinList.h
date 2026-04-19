// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../../Core/UI_CoreBase.h"
#include "UI_CharacterSkinList.generated.h"

//ֻ????????
UCLASS()
class MOBYGAME_API UUI_CharacterSkinList : public UUI_CoreBase
{
	GENERATED_BODY()	

	UPROPERTY(meta = (BindWidget))
	class UButton *SkinButton;

	UPROPERTY(meta = (BindWidget))
	class UCanvasPanel *SkinPanel;

public:
	UUI_CharacterSkinList(const FObjectInitializer& ObjectInitializer);
	
	virtual void NativeConstruct();

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime)override;

	UFUNCTION(BlueprintCallable,Category = "Event")
	void Append(TArray<UWidget *> MySlot);

	void Clear();

	int32 Num();

	UFUNCTION()
	void OnPressed();

	UFUNCTION()
	void OnReleased();

	void SetID(class UCanvasPanelSlot *CanvasPanelSlot);

	FORCEINLINE FVector2D GetLocalSize() { return LocalSize; }

	bool IsCurrentPage();

protected:
	virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);

private:

	void DownEvent(UWidget *MySlot);

	UPanelSlot *ContainSlot(UWidget *MySlot);
private:

	FVector2D ImageSize;
	TArray<FVector2D> Postion;
	bool bDownIt;
	FVector2D LocalSize;
};
