// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "HCTHUD.generated.h"

/**
 * 
 */
UCLASS()
class HOICHOTET2026_API AHCTHUD : public AHUD
{
	GENERATED_BODY()
	
public:
	AHCTHUD();
	
	UUserWidget* GetHUDWidgetInstance() const { return HUDWidgetInstance; }
	
protected:
	virtual void BeginPlay() override;
	
	// set Widget in BP
	UPROPERTY()
	TSubclassOf<UUserWidget> HUDWidgetClass;
	
private:
	// Runtime instance
	UPROPERTY()
	UUserWidget* HUDWidgetInstance;
};
