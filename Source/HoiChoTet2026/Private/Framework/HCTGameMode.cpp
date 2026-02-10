// Fill out your copyright notice in the Description page of Project Settings.



#include "HoiChoTet2026/Public/Framework/HCTGameMode.h"
#include "HoiChoTet2026/Public/Framework/HCTHUD.h"
#include "HoiChoTet2026/Public/Framework/HCTPawn.h"
#include "UObject/ConstructorHelpers.h"

AHCTGameMode::AHCTGameMode()
{
	// DefaultPawnClass = AHCTPawn::StaticClass();
	HUDClass = AHCTHUD::StaticClass();
}

void AHCTGameMode::StartPlay()
{
	Super::StartPlay();

	// If designers set a pawn class in the editor, use it as the default pawn class at start
	if (DefaultPawnClassEditable != nullptr)
	{
		DefaultPawnClass = DefaultPawnClassEditable;
	}
}
