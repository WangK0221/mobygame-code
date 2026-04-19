// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#if WITH_EDITOR
int GameCount = 0;
#endif

#define MOBA_BUFF(InValue1,InValue2) \
if (WeakPtr.IsValid()) \
{ \
	float NewValue = 0.f; \
	for (auto& Tmp : WeakPtr.Pin()->Attributes) \
	{ \
		if (Tmp.Value.Type != ESlotAttributeType::SLOTATTRIBUTETYPE_SKILL){ \
			if (Tmp.Value.##InValue2##.GainType == ESlotAttributeGainType::SLOTATTRIBUTETYPE_ADD)\
			{ \
				NewValue += Tmp.Value.##InValue2##.Value; \
			} \
			else if (Tmp.Value.##InValue2##.GainType == ESlotAttributeGainType::SLOTATTRIBUTETYPE_SUBTRACT) \
			{ \
				NewValue -= Tmp.Value.##InValue2##.Value; \
			}}\
	} \
	return InValue1 + NewValue; \
} \
return InValue1; 

#define MOBA_BUFF_GET(InValue) \
float FCharacterAttribute::Get##InValue##() const \
{ \
	MOBA_BUFF(InValue,InValue); \
}

#define MOBA_BUFF_GET_DIFF(InValue1,InValue2) \
float FCharacterAttribute::Get##InValue1##() const \
{ \
	MOBA_BUFF(InValue1,InValue2); \
}

#if PLATFORM_WINDOWS
#define SEND_DATA(InProtocols,...) \
if (UMobyGameInstance* InGameInstance_A = GetGameInstance<UMobyGameInstance>()) \
{ \
	SIMPLE_CLIENT_SEND(InGameInstance_A->GetClient(), InProtocols,__VA_ARGS__); \
}
#else
#define SEND_DATA(InProtocols,args...) \
if (UMobyGameInstance* InGameInstance_A = GetGameInstance<UMobyGameInstance>()) \
{ \
	SIMPLE_CLIENT_SEND(InGameInstance_A->GetClient(), InProtocols,##args); \
}
#endif
