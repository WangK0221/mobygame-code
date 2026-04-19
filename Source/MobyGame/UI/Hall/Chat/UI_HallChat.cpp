// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_HallChat.h"
#include "Components/ComboBoxString.h"
#include "Components/EditableTextBox.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "Components/ScrollBoxSlot.h"

void UUI_HallChat::NativeConstruct()
{
	Super::NativeConstruct();

	if (InputBox)
	{
		InputBox->OnTextCommitted.AddDynamic(this, &UUI_HallChat::InputText);
	}
}

void UUI_HallChat::NativeDestruct()
{
	Super::NativeDestruct();

	if (ChatList)
	{
		ChatList->ClearChildren();
	}
}

UUI_ChatElement *UUI_HallChat::CreateChatElement(UClass *ElementClass)
{ 
	UUI_ChatElement *ChatElement = CreateWidget<UUI_ChatElement>(GetWorld(),ElementClass);

	if (ChatElement)
	{
		ChatElement->SetParents(this);
	}

	return ChatElement;
}

void UUI_HallChat::InputText(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (InputBox)
	{
		switch (CommitMethod)
		{
		case ETextCommit::Default:
			break;
		case ETextCommit::OnEnter:
		{
			PlayerChat(Text);
			break;
		}
		case ETextCommit::OnUserMovedFocus:
			break;
		case ETextCommit::OnCleared:
		{
			InputBox->SetText(FText::FromString(TEXT("")));
			break;
		}
		}
	}
}

void UUI_HallChat::SimulatedPlayer(const FText& Text)
{
	PlayerChat(Text,false);
}

void UUI_HallChat::PlayerChat(const FText& Text, bool IsRight)
{
	UClass *CurrentClass = nullptr;

	if (IsRight)
	{
		CurrentClass = RightChatElementClass;
	}
	else
	{
		CurrentClass = LiftChatElementClass;
	}

	if (ChatList)
	{
		UUI_ChatElement* ChildText = CreateChatElement(CurrentClass);
		if (ChildText)
		{
			ChildText->SetText(Text);	//????

			if (ChatList->GetChildrenCount() > 100)
			{
				//?ѵ??????
				ChatList->RemoveChildAt(0);
			}
			else
			{
				UScrollBoxSlot *ScrollBoxSlot = Cast<UScrollBoxSlot>(ChatList->AddChild(ChildText));
				if (ScrollBoxSlot)
				{
					if (IsRight)
					{
						ScrollBoxSlot->SetHorizontalAlignment(HAlign_Right);
					}
					else
					{
						ScrollBoxSlot->SetHorizontalAlignment(HAlign_Left);
					}	
				}
			}

			//????????
			ChatList->ScrollToEnd();
		}
	}
}

