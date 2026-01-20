// Fill out your copyright notice in the Description page of Project Settings.


#include "HCTGameMode.h"
#include "HCTHUD.h"
#include "HCTPawn.h"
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
