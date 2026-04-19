// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../Core/UI_Slot.h"
#include "MobyGame/Table/SlotAttribute.h"
#include "UI_SkillSlot.generated.h"

class UProgressBar;
class UButton;

/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_SkillSlot : public UUI_Slot
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	UButton* UpdateLevelButton;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* SkillLv;
public:
	virtual void NativeConstruct() override;

	//Tick
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	virtual void OnClickedWidget();

	virtual void OnReleasedClickedWidget();

	virtual UWidget* GetTip();

	void OnResponseUpdateLevel();

	virtual void UpdateSlot();

protected:
	void InitPlayerSkillCache();

public:
	FORCEINLINE UProgressBar* GetSkillLv() { return SkillLv; }
	FORCEINLINE UButton* GetUpdateLevelButton() { return UpdateLevelButton; }

protected:
	UFUNCTION()
	void OnClickedUpdateLevel();

protected:
	//?ק?Ӧ
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

private:
	UPROPERTY()
	FSlotAttribute BaseCache;
};
