// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "UI_Login.h"
#include "Components/EditableTextBox.h"
#include "Components/Button.h"
#include "UI_LoginMain.h"
#include "Components/TextBlock.h"
#include "../../MobyGameType.h"
#include "ThreadManage.h"
#include "Protocols/LoginProtocols.h"
#include "SimpleFileHelperBPLibrary.h"

UUI_Login::UUI_Login(const FObjectInitializer& ObjectInitializer)
	:Super(ObjectInitializer)
{

}

void UUI_Login::NativeConstruct()
{
	Super::NativeConstruct();

	SignInButton->OnReleased.AddDynamic(this, &UUI_Login::SignInGame);
	SignUpButton->OnReleased.AddDynamic(this, &UUI_Login::SignUpGame);

	//??????
	if (!DecryptionFromLocal(FPaths::ProjectDir() / TEXT("User")))
	{
		//PrintLog(TEXT("No account detected."));
	}
}

void UUI_Login::NativeDestruct()
{
	Super::NativeDestruct();
}

bool UUI_Login::IsAccountValid()
{
	bool bIsValid = false;

	if (Account)
	{
		if (Account->GetText().ToString().Len() >= 6)
		{
			bIsValid = true;
		}
		else
		{
			LoginMsg("Accounts need to be greater than or equal to 6 bits.");
		}
	}
	else
	{
		LoginMsg("Account Instance non-existent.");
	}
	
	return bIsValid;
}

bool UUI_Login::IsPasswordValid()
{
	bool bIsValid = false;

	if (Password)
	{
		if (Password->GetText().ToString().Len() >= 6)
		{
			bIsValid = true;
		}
		else
		{
			LoginMsg("Password need to be greater than or equal to 6 bits.");
		}
	}
	else
	{
		LoginMsg("Password Instance non-existent.");
	}

	return bIsValid;
}

void UUI_Login::SignInGame()
{
	bool bIsValid = false;

	if (IsAccountValid())
	{
		if (IsPasswordValid())
		{
			if (UUI_LoginMain *InLoginMain = GetParents<UUI_LoginMain>())
			{
				InLoginMain->SignInGame();
			}

			return;
		}
	}

	//?????ͷ????
	// play the shaking head animation.
	PlayAnimation(GetNameWidgetAnimation(TEXT("TipAnimation")));
}

void UUI_Login::SignUpGame()
{
	if (GetParents<UUI_LoginMain>())
	{
		GetParents<UUI_LoginMain>()->OpenRegisterUI();
	}
}

void UUI_Login::LoginMsg(FString Mes)
{
	if (LoginMes)
	{
		LoginMes->SetText(FText::FromString(Mes));
	}
}

bool UUI_Login::EncryptionToLocal(const FString& InPaths)
{
	FString AccountString = Account->GetText().ToString();
	FString PasswordString = Password->GetText().ToString();

	//???
	FString InCypPaths = InPaths;
	FPaths::NormalizeFilename(InCypPaths);//\\->/
	InCypPaths.RemoveFromEnd(TEXT("/"));

	if (!AccountString.IsEmpty() && !PasswordString.IsEmpty() && !InPaths.IsEmpty())
	{
		TArray<uint8> PasswordBuff;
		FSimpleIOStream Stream(PasswordBuff);

		Stream << PasswordString;

		FString HashKey = FMD5::HashAnsiString(*AccountString);
		for (int32 i = 0; i < 32; i++)
		{
			HashKey = FMD5::HashAnsiString(*HashKey);
		}

		if (!HashKey.IsEmpty())
		{
			int32 Remain = 0;
			int32 Total = PasswordBuff.Num();
			if (Total % 16)
			{
				float Value = (float)Total / 16.f;
				int32 Ceil = FMath::CeilToInt(Value);

				int32 CeilTotal = Ceil * 16;
				Remain = CeilTotal - Total;
			}

			for (int32 i = 0; i < Remain; i++)
			{
				uint8 Tmp = 0;
				Stream << Tmp;
			}

			ANSICHAR* InKey = TCHAR_TO_UTF8(*HashKey);
			FAES::EncryptData(PasswordBuff.GetData(), PasswordBuff.Num(), InKey);

			//ɾ?????ɰ汾??˻?????
			IFileManager::Get().DeleteDirectory(*InCypPaths);

			FFileHelper::SaveArrayToFile(PasswordBuff, *(InCypPaths / AccountString + TEXT(".arpg")));

			return true;
		}
	}

	return false;
}

bool UUI_Login::DecryptionFromLocal(const FString& InPaths)
{
	FString InCypPaths = InPaths;
	FPaths::NormalizeFilename(InCypPaths);//\\->/
	InCypPaths.RemoveFromEnd(TEXT("/"));

	//Ѱ????޸Ĺ????
	FString RecentlyModifiedFile;
	if (USimpleFileHelperBPLibrary::GetRecentlyModifiedFile(RecentlyModifiedFile, InPaths, true, TEXT(".arpg")))
	{
		//D:\new_new_vide2\111.arpg
		FString FilenameHeard = FPaths::GetCleanFilename(RecentlyModifiedFile);

		//??????
		TArray<uint8> InByte;
		FFileHelper::LoadFileToArray(InByte, *RecentlyModifiedFile);

		FilenameHeard.RemoveFromEnd(TEXT(".arpg"));

		if (InByte.Num() > 0)
		{
			FString HashKey = FMD5::HashAnsiString(*FilenameHeard);
			for (int32 i = 0; i < 32; i++)
			{
				HashKey = FMD5::HashAnsiString(*HashKey);
			}

			if (!HashKey.IsEmpty())
			{
				FSimpleIOStream Stream(InByte);

				ANSICHAR* InKey = TCHAR_TO_UTF8(*HashKey);
				FAES::DecryptData(InByte.GetData(), InByte.Num(), InKey);

				FString PasswordString;
				Stream >> PasswordString;

				Account->SetText(FText::FromString(FilenameHeard));
				Password->SetText(FText::FromString(PasswordString));

				return true;
			}
		}
	}

	return false;
}

FString UUI_Login::GetAccountString() const
{
	return Account->GetText().ToString();
}

FString UUI_Login::GetPasswordString() const
{
	return Password->GetText().ToString();
}
