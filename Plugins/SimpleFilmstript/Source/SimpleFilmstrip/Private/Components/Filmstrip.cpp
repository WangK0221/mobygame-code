// Copyright (C) RenZhai.2023.All Rights Reserved.

#include "Components/Filmstrip.h"
#include "Widget/SFilmstrip.h"
#include "Blueprint/UserWidget.h"
#include "Engine/Blueprint.h"

#define LOCTEXT_NAMESPACE "Filmstrip"

UFilmstrip::UFilmstrip(class FObjectInitializer const& InObjectInitializer)
	:Super(InObjectInitializer)
	, ShowTime(4.f)
	, ChangeTime(1.6f)
	, FilmstripPlayType(FFilmstripPlayType::FILMSTRIPPLAY_DEFAULT)
{
	Clipping = EWidgetClipping::ClipToBounds;
}

void UFilmstrip::InitResources()
{
	if (Handle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(Handle);
	}

	if (LinkInfo.Num())
	{
		AddDelayTextures(LinkInfo);
	}
}

FReply UFilmstrip::SlateHandleLinkClicked(const FString InURL)
{
	OnClickedLinkEvent.Broadcast(InURL);

	return FReply::Handled();
}

void UFilmstrip::Previous()
{
	if (MyFilmstrip.IsValid())
	{
		MyFilmstrip->Previous();
	}
}

void UFilmstrip::Nest()
{
	if (MyFilmstrip.IsValid())
	{
		MyFilmstrip->Nest();
	}
}

TSharedRef<SWidget> UFilmstrip::RebuildWidget()
{
	MyFilmstrip = SNew(SFilmstrip)
		.ShowTime(ShowTime)
		.ChangeTime(ChangeTime)
		.PlayStyle(FilmstripPlayType)
		.OnLinkClicked(BIND_UOBJECT_DELEGATE(FOnLinkClicked,SlateHandleLinkClicked));

//#if WITH_EDITOR
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(Handle,this,&UFilmstrip::InitResources,0.1f);
	}
//#endif
	return MyFilmstrip.ToSharedRef();
}

void UFilmstrip::ReleaseSlateResources(bool bReleaseChildren)
{
	Super::ReleaseSlateResources(bReleaseChildren);

	MyFilmstrip.Reset();
//	Brushs.Empty();

	if (Handle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(Handle);
	}
}

void UFilmstrip::AddDelayTextures(const TArray<FFilmstripLinkInfo> &InLinkInfo, bool bMatchSize /*= true*/)
{
	if (MyFilmstrip.IsValid())
	{
		MyFilmstrip->ClearChildren();

		Brushs.Empty();

		for (auto& Tmp : InLinkInfo)
		{
			if (UTexture2D *InTexture = Cast<UTexture2D>(Tmp.Texture))
			{
				AddTexture(InTexture, Tmp.Link, bMatchSize);
			}
			else if (UWidget *InWidget = Cast<UWidget>(Tmp.Texture))
			{
				AddWidget(InWidget);
			}
			else if (UBlueprint *InUserBlueprint = Cast<UBlueprint>(Tmp.Texture))
			{
				TSubclassOf<UUserWidget> BlueprintClass = InUserBlueprint->GeneratedClass;
				if (UUserWidget *InNewUserWidget = CreateWidget<UUserWidget>(GetWorld(), BlueprintClass))
				{
					AddWidget(InNewUserWidget);
				}
			}
		}
	}
}

void UFilmstrip::AddTexture(UTexture2D* InImage,const FString &InURL ,bool bMatchSize )
{
	Brushs.Add(FSlateBrush());
	FSlateBrush& Brush = Brushs.Last();

	Brush.SetResourceObject(InImage);

	if (InImage)
	{
		InImage->bForceMiplevelsToBeResident = true;
		InImage->bIgnoreStreamingMipBias = true;
	}

	if (bMatchSize)
	{
		if (InImage)
		{
			Brush.ImageSize.X = InImage->GetSizeX();
			Brush.ImageSize.Y = InImage->GetSizeY();
		}
		else
		{
			Brush.ImageSize = FVector2D(0, 0);
		}
	}

	if (MyFilmstrip.IsValid())
	{
		MyFilmstrip->SetImage(&Brush, InURL);
	}
}

void UFilmstrip::AddWidget(UWidget* InWidget)
{
	if (InWidget)
	{
		if (MyFilmstrip.IsValid())
		{
			TSharedRef<SWidget> InWodget = InWidget->TakeWidget();
			MyFilmstrip->SetWidget(InWodget);
		}
	}	
}

void UFilmstrip::ExecutionDrawFilmstrip()
{
	if (GetWorld())
	{
		if (Handle.IsValid())
		{
			GetWorld()->GetTimerManager().ClearTimer(Handle);
		}

		GetWorld()->GetTimerManager().SetTimer(Handle, this, &UFilmstrip::InitResources, 0.1f);
	}
}

void UFilmstrip::AddTextures(const TArray<FFilmstripLinkInfo>& InLinkInfo)
{
	LinkInfo = InLinkInfo;

	ExecutionDrawFilmstrip();
}

void UFilmstrip::AppendTextures(const TArray<FFilmstripLinkInfo> &InLinkInfo)
{
	LinkInfo.Append(InLinkInfo);

	ExecutionDrawFilmstrip();
}

void UFilmstrip::SetFilmstripIndex(int32 InIndex)
{
	if (MyFilmstrip.IsValid())
	{
		MyFilmstrip->JumpToIndex(InIndex);
	}
}

int32 UFilmstrip::GetSlotsNum()
{
	if (MyFilmstrip.IsValid())
	{
		return MyFilmstrip->GetSlotsNum();
	}

	return INDEX_NONE;
}

int32 UFilmstrip::GetCurrentIndex()
{
	if (MyFilmstrip.IsValid())
	{
		return MyFilmstrip->GetCurrentIndex();
	}

	return INDEX_NONE;
}

#if WITH_EDITOR
const FText UFilmstrip::GetPaletteCategory()
{
	return LOCTEXT("Renzhai", "Renzhai");
}
#endif

#if WITH_EDITORONLY_DATA
//~ Begin UObject Interface
void UFilmstrip::PostLoad()
{
	Super::PostLoad();
}
//~ End UObject Interface
#endif

#undef LOCTEXT_NAMESPACE
