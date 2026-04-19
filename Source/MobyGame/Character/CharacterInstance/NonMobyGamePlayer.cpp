// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "NonMobyGamePlayer.h"
#include "ThreadManage.h"

void ANonMobyGamePlayer::Die()
{
	GThread::Get()->GetCoroutines().BindLambda(2.f, [&]()
	{
		//????Ƴ????
		if (AMobyGameState *InGameState = GetWorld()->GetGameState<AMobyGameState>())
		{
			//??? ??????
			InGameState->RemoveCharacterAILocation(GetPlayerID());

			//??????ɫ???
			InGameState->RemoveCharacterData(GetPlayerID());
		}

		Destroy();
	});
}
