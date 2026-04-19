// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_Chat.h"
#include "Components/ComboBoxString.h"
#include "Components/EditableTextBox.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"

void UUI_Chat::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (InputBox)
	{
		InputBox->OnTextCommitted.AddDynamic(this, &UUI_Chat::InputText);
	}
}

void UUI_Chat::NativeDestruct()
{
	Super::NativeDestruct();

	if (ChatList)
	{
		ChatList->ClearChildren();
	}
}

void UUI_Chat::InputText(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (InputBox)
	{
		switch (CommitMethod)
		{
		case ETextCommit::Default:
			break;
		case ETextCommit::OnEnter:
		{
			if (ChatList)
			{
				UTextBlock* ChildText = NewObject<UTextBlock>(GetWorld());
				if (ChildText)
				{
					FString PlayerChat(TEXT("[Monster_C]"));
					PlayerChat += InputBox->GetText().ToString();
					
					ChildText->SetText(FText::FromString(PlayerChat));	//????

					FSlateFontInfo FontInfo = ChildText->GetFont();
					FontInfo.Size = 22;
					ChildText->SetFont(FontInfo);
					ChildText->SetAutoWrapText(true);


					if (ChatList->GetChildrenCount() > 35)
					{
						//?ѵ??????
						ChatList->RemoveChildAt(0);
					}
					else
					{
						ChatList->AddChild(ChildText);
					}	

					//????????
					ChatList->ScrollToEnd();
				}
			}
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
