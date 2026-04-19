// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "../../Core/UI_CoreBase.h"
#include "UI_Chat.generated.h"

/**
 * 
 */
UCLASS()
class MOBYGAME_API UUI_Chat : public UUI_CoreBase
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
		class UScrollBox *ChatList;

	UPROPERTY(meta = (BindWidget))
		class UEditableTextBox *InputBox;

	UPROPERTY(meta = (BindWidget))
		class UComboBoxString *ChatType;

public:
	virtual void NativeConstruct();
	virtual void NativeDestruct();

	UFUNCTION()
	void InputText(const FText& Text, ETextCommit::Type CommitMethod);
};
