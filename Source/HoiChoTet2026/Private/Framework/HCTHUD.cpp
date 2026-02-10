// Fill out your copyright notice in the Description page of Project Settings.



#include "HoiChoTet2026/Public/Framework/HCTHUD.h"
#include "UObject/ConstructorHelpers.h"
#include "Blueprint/UserWidget.h"

AHCTHUD::AHCTHUD()
{
	// You can set default widget class here if needed
	static ConstructorHelpers::FClassFinder<UUserWidget> WidgetClass(TEXT("/Game/Widgets/WBP_WidgetHCT.WBP_WidgetHCT_C"));
	// append _C for Blueprint asset
	if (WidgetClass.Succeeded())
	{
	    HUDWidgetClass = WidgetClass.Class;
		UE_LOG(LogTemp, Warning, TEXT("Successfully found BP Widget class"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to find BP Widget class"));
	}
	
	if (HUDWidgetClass)
	{
		HUDWidgetInstance = CreateWidget<UUserWidget>(GetWorld(), HUDWidgetClass);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("HUDWidgetInstance is nullptr"));
	}
}

void AHCTHUD::BeginPlay()
{
	Super::BeginPlay();
	
}
