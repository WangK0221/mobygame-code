// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once
#include "CoreMinimal.h"

namespace R
{
	int32 CheckNumbers(int32 IndexA, int32 IndexB)
	{
		int32 TemIndex = 0;
		if (IndexA >= IndexB)
		{
			TemIndex = IndexB;
		}
		else
		{
			TemIndex = IndexA;
		}

		return TemIndex;
	}

	//ģ?????????Widget
	template<class UserObject, class WidgetArray, class T>
	UserObject* CreateAssistWidget(T* ThisClass, UClass* AssistClass, WidgetArray* UI_WidgetArray)
	{
		UserObject* Object = nullptr;

		if (AssistClass)
		{
			//???Ŷ???
			if (!UI_WidgetArray->IsWidgetArrayOpen())
			{
				ThisClass->OpenWidgetArray();
			}

			if (UI_WidgetArray->GetArrayChild())
			{
				if (UI_WidgetArray->GetArrayChild()->IsA(AssistClass))
				{
					ThisClass->CloseWidgetArray();

					return Object;
				}
				else
				{
					UI_WidgetArray->RemoveAllChild();
				}
			}

			Object = CreateWidget<UserObject>(ThisClass->GetWorld(), AssistClass);
			if (Object)
			{
				if (UI_WidgetArray->AddChildIn(Object))
				{
					Object->SetParents(ThisClass);
				}
				else
				{
					Object->RemoveFromParent();
				}
			}
		}

		return Object;
	}
}
