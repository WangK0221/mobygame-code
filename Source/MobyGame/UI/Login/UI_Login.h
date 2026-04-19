// Copyright (C) RenZhai.2023.All Rights Reserved.

/*********************************************************
*
* @author			RenZhai						(?լ) 
* @date				2018, 09, 28, 10:30: 00		(2018?09?28?10:30 : 00)
* @brief			Landing UI					(???UI???
* @see
* @tutorial See		http://www.aboutcg.org/course/tut_ue4programming_180119/
* @note
**********************************************************/
#pragma once

#include "CoreMinimal.h"
#include "../Core/UI_CoreBase.h"
#include "UI_Login.generated.h"

class UUI_LoginMain;

UCLASS()
class UUI_Login : public UUI_CoreBase
{
	GENERATED_BODY()
	
	//???????
	//account input instance
	UPROPERTY(meta = (BindWidget))
	class UEditableTextBox *Account;

	//????ʵ?
	//password input instance
	UPROPERTY(meta = (BindWidget))
	class UEditableTextBox *Password;

	//?????
	// login game
	UPROPERTY(meta = (BindWidget))
	class UButton *SignInButton;

	//????????
	// simple registration instance
	UPROPERTY(meta = (BindWidget))
	class UButton *SignUpButton;

	//?ʾ Game
	// hint Game
	UPROPERTY(meta = (BindWidget))
	class UTextBlock *TipText;

	//????Ϣ
	// landing information
	UPROPERTY(meta = (BindWidget))
	class UTextBlock *LoginMes;
	
public:
	UUI_Login(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct();

	virtual void NativeDestruct();

	//?????ؿͻ???˻?????????
	// check whether local client account input is meaningful.
	bool IsAccountValid();

	//?????ؿͻ???????Ƿ????
	// check whether the local client password entry is meaningful.
	bool IsPasswordValid();

	//?????
	// login game
	UFUNCTION()
	void SignInGame();

	//ע??
	//register
	UFUNCTION()
	void SignUpGame();

	//?ʾ?????
	//@Mes		?ʾ??
	//prompt error message
	//@Mes prompt content
	void LoginMsg(FString Mes);

public:
	FString GetAccountString() const;
	FString GetPasswordString() const;

public:
	//?ô????MMOARPG?γ?
	bool EncryptionToLocal(const FString& InPaths);
	bool DecryptionFromLocal(const FString& InPaths);
};
