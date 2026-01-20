// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "HCTPawn.generated.h"

class UFloatingPawnMovement;

UCLASS()
class HOICHOTET2026_API AHCTPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AHCTPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	// The Pawn must have a movement component to respond to AddMovementInput. (CharacterMovementComponent or FloatingPawnMovement)
	UPROPERTY(VisibleAnywhere)
	UFloatingPawnMovement* MovementComponent;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

};
