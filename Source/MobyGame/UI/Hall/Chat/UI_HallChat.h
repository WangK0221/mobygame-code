// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Element/UI_ChatElement.h"
#include "../../Core/UI_CoreBase.h"
#include "UI_HallChat.generated.h"


UCLASS()
class MOBYGAME_API UUI_HallChat : public UUI_CoreBase
{
	GENERATED_BODY()
	
	
	UPROPERTY(meta = (BindWidget))
		class UScrollBox *ChatList;

	UPROPERTY(meta = (BindWidget))
		class UEditableTextBox *InputBox;

	UPROPERTY(meta = (BindWidget))
		class UComboBoxString *ChatType;

	UPROPERTY(EditDefaultsOnly, Category = UI)
		TSubclassOf<class UUI_ChatElement> LiftChatElementClass;

	UPROPERTY(EditDefaultsOnly, Category = UI)
		TSubclassOf<class UUI_ChatElement> RightChatElementClass;

public:

	virtual void NativeConstruct();

	virtual void NativeDestruct();

	UUI_ChatElement *CreateChatElement(UClass *ElementClass);

	UFUNCTION()
	void InputText(const FText& Text, ETextCommit::Type CommitMethod);

	//ģ???ҶԻ?
	void SimulatedPlayer(const FText& Text);

private:

	void PlayerChat(const FText& Text,bool IsRight = true);
};
