// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "HCTGameMode.generated.h"

/**
 * 
 */
UCLASS()
class HOICHOTET2026_API AHCTGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	AHCTGameMode();
	
	// Allow designers to pick a pawn class in the editor (per-level or per-default object)
	// If set, this will be assigned to DefaultPawnClass at StartPlay.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GameMode")
	TSubclassOf<APawn> DefaultPawnClassEditable;
	
protected:
	virtual void StartPlay() override;
};
