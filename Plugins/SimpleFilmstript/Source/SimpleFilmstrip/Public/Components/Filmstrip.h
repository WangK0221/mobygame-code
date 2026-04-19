// Copyright (C) RenZhai.2023.All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/Widget.h"
#include "../FilmstripType.h"
#include "Filmstrip.generated.h"

class SFilmstrip;

/* The following website explains how to use this set of plug-ins
 * DocURL??			    https://zhuanlan.zhihu.com/p/372346306
 * Here's how to develop the current plug-in
 * MarketplaceURL :     https://www.aboutcg.org/courseDetails/1228/introduce
 * If you want to learn more about the UE4 tutorial, please refer to:
 * URL :				https://renzhai.net/390.html
 * If you want to learn about the series of tutorials and related plug-ins, you can follow my blog
 * URL :				http://renzhai.net/
 * If you want to know our next course arrangement,
 * you can search the WeChat public house for your attention, then we will push a lot of technical articles.
 * Sina blog            https://weibo.com/bzrz/profile?S=6cm7d0 // this blog hasn't been used for three or four years now.
 * Maybe you can re enable the first connection later
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnClickedLinkEvent,FString,InLinkURL);

UCLASS()
class SIMPLEFILMSTRIP_API UFilmstrip : public UWidget
{
	GENERATED_UCLASS_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Filmstrip)
	TArray<FFilmstripLinkInfo> LinkInfo;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Filmstrip)
	float ShowTime;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Filmstrip)
	float ChangeTime;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Filmstrip)
	FFilmstripPlayType FilmstripPlayType;

public:
	UPROPERTY(BlueprintAssignable, Category = "Filmstrip|Event")
	FOnClickedLinkEvent OnClickedLinkEvent;

public:
	UFUNCTION(BlueprintCallable, Category = "Filmstrip")
	void AddTextures(const TArray<FFilmstripLinkInfo> &InLinkInfo);

	UFUNCTION(BlueprintCallable, Category = "Filmstrip")
	void AppendTextures(const TArray<FFilmstripLinkInfo> &InLinkInfo);

	UFUNCTION(BlueprintCallable, Category = "Filmstrip")
	void SetFilmstripIndex(int32 InIndex);

	UFUNCTION(BlueprintPure, Category = "Filmstrip")
	int32 GetSlotsNum();

	UFUNCTION(BlueprintPure, Category = "Filmstrip")
	int32 GetCurrentIndex();

	UFUNCTION(BlueprintCallable, Category = "Filmstrip")
	void Previous();
	
	UFUNCTION(BlueprintCallable, Category = "Filmstrip")
	void Nest();
#if WITH_EDITORONLY_DATA
	//~ Begin UObject Interface
	virtual void PostLoad() override;
	//~ End UObject Interface
#endif

#if WITH_EDITOR
	//~ Begin UWidget Interface
	virtual const FText GetPaletteCategory() override;
	//~ End UWidget Interface
#endif
protected:
	void AddDelayTextures(const TArray<FFilmstripLinkInfo> &InLinkInfo, bool bMatchSize = true);
	void AddTexture(UTexture2D* InImage,const FString& InURL , bool bMatchSize = true);
	void AddWidget(UWidget* InWidget);
	void ExecutionDrawFilmstrip();

	UFUNCTION()
	void InitResources();

	FReply SlateHandleLinkClicked(const FString InURL);
protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void ReleaseSlateResources(bool bReleaseChildren);
protected:

	TArray<FSlateBrush> Brushs;
	TSharedPtr<SFilmstrip> MyFilmstrip;

	FTimerHandle Handle;
};
