// Fill out your copyright notice in the Description page of Project Settings.


#include "HCTPawn.h"
#include "GameFramework/FloatingPawnMovement.h"

// Sets default values
AHCTPawn::AHCTPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	// add Floating Pawn Movement component
	MovementComponent = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("MovementComponent"));
	MovementComponent->UpdatedComponent = RootComponent;
}

// Called when the game starts or when spawned
void AHCTPawn::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AHCTPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AHCTPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

