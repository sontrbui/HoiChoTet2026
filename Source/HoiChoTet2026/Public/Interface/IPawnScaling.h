// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "IPawnScaling.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UIPawnScaling : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class HOICHOTET2026_API IIPawnScaling
{
	GENERATED_BODY()

public:
	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
	UFUNCTION()
	virtual void MakePawnBigger() = 0;
	
	UFUNCTION()
	virtual void MakePawnSmaller() = 0;
};
