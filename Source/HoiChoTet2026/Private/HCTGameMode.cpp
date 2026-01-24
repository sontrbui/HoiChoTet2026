// Fill out your copyright notice in the Description page of Project Settings.



#include "HoiChoTet2026/Public/HCTGameMode.h"
#include "HoiChoTet2026/Public/HCTHUD.h"
#include "HoiChoTet2026/Public/HCTPawn.h"
#include "UObject/ConstructorHelpers.h"

AHCTGameMode::AHCTGameMode()
{
	DefaultPawnClass = AHCTPawn::StaticClass();
	HUDClass = AHCTHUD::StaticClass();
}

void AHCTGameMode::StartPlay()
{
	Super::StartPlay();
}
