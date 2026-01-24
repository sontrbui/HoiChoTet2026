// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "HCTPawn.generated.h"

class UBoxComponent;
class UFloatingPawnMovement;

UCLASS()
class HOICHOTET2026_API AHCTPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AHCTPawn();
	
	/** Please add a variable description */
	UPROPERTY(BlueprintReadWrite, VisibleAnywhere, Category="Default", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UBoxComponent> BoxCollision;

	/** Please add a variable description */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category="Default")
	TObjectPtr<UStaticMeshComponent> StaticMesh;
	
	// Called when player presses the interact key to switch possession of pawn
	void Interact();
	
	// Reference to the overlapping pawn
	UPROPERTY()
	class AHCTPawn* OverlappingPawn; // Pawn A, the pawn currently controlled by player
	
	UPROPERTY()
	class AHCTPawn* OverlappedPawn; // Pawn B, a pawn on world

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	// The Pawn must have a movement component to respond to AddMovementInput. (CharacterMovementComponent or FloatingPawnMovement)
	UPROPERTY(VisibleAnywhere)
	UFloatingPawnMovement* MovementComponent;
	
	// Tracks if player is inside the box
	bool bPlayerInside;
	
	// Overlap events
	UFUNCTION()
	void OnBoxBeginOverlap(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);
	
	UFUNCTION()
	void OnBoxEndOverlap(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

};
