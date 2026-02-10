// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h" 
#include "GameFramework/PlayerController.h"
#include "HCTPlayerController.generated.h"

/**
 * 
 */
class UInputAction;
class UInputMappingContext;

UCLASS()
class HOICHOTET2026_API AHCTPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	
	// Called by a pawn when it detects a player-controlled pawn has collided with it.
	UFUNCTION()
	void NotifyCollidedPawn(AHCTPawn* CollidedPawn);

	// Stores the last collided pawn pointer received from a pawn.
	UPROPERTY()
	AHCTPawn* CollidedPawnCandidate = nullptr;

protected:
	
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	
	UFUNCTION()
	void PossesNearestPawns();
	
	UFUNCTION()
	AHCTPawn* FindNearestPossessablePawn(TArray<AHCTPawn*>& Pawns);
	
	UPROPERTY()
	UUserWidget* PCOwnedWidgetInstance;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input")
	UInputAction* MoveAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input")
	UInputAction* LookAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input")
	UInputAction* PossessToggleAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input")
	UInputMappingContext* PossessMappingContext;
	
private:
	UFUNCTION()
	void ToggleBoxOverlappedPossess();
};
