// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once
#include "MobyGameInstance.h"

static const FString TestOnLineIP =
#if WITH_EDITOR
"127.0.0.1";
#else
"106.14.82.241";
#endif

//????????ĵ????
#if WITH_EDITOR
#define RoomCountdown 10
#else
#define RoomCountdown 30
#endif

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
