// Fill out your copyright notice in the Description page of Project Settings.


#include "HoiChoTet2026/Public/Framework/HCTPawn.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameTag/PawnGameTag.h"
#include "Components/BoxComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "HoiChoTet2026/HoiChoTet2026.h"
#include "HoiChoTet2026/Public/Framework/HCTPlayerController.h"

// Sets default values
AHCTPawn::AHCTPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	// add Floating Pawn Movement component
	MovementComponent = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("MovementComponent"));
	MovementComponent->UpdatedComponent = RootComponent;
	
	// create box collision component
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	RootComponent = BoxCollision;
	
	// Default size
	BoxCollision->SetBoxExtent(FVector(70.f, 70.f, 70.f));
	
	// Enable collision
	BoxCollision->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	BoxCollision->SetCollisionProfileName(TEXT("Trigger"));
	BoxCollision->SetGenerateOverlapEvents(true);
	
	// Allow editing transform in Blueprint
	BoxCollision->SetMobility(EComponentMobility::Movable);
	
	// create static mesh component
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(RootComponent);
	StaticMesh->SetMobility(EComponentMobility::Movable);
	
	// Bind overlap events
	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &AHCTPawn::OnBoxBeginOverlap);
	BoxCollision->OnComponentEndOverlap.AddDynamic(this, &AHCTPawn::OnBoxEndOverlap);
	
	bPlayerInside = false;
	
	PawnGameTag.AddTag(Pawn_Possessable);
}

// Called when the game starts or when spawned
void AHCTPawn::BeginPlay()
{
	Super::BeginPlay();
	
}


// call on Pawn B when Pawn A move into box collision of Pawn B
void AHCTPawn::OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// OtherActor is Pawn A currently controlled by player
	AHCTPawn* PawnActor = Cast<AHCTPawn>(OtherActor);
	if (PawnActor && PawnActor->IsPlayerControlled())
	{
		bPlayerInside = true;
		UE_LOG(LogTemp, Warning, TEXT("Player entered possession zone."));

		// Notify the player's controller about this collided pawn (this)
		if (AController* Ctrl = PawnActor->GetController())
		{
			AHCTPlayerController* PC = Cast<AHCTPlayerController>(Ctrl);
			if (PC)
			{
				PC->NotifyCollidedPawn(this);
			}
		}
	}
}

// call on Pawn B when Pawn A move into box collision of Pawn B
void AHCTPawn::OnBoxEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	APawn* PawnActor = Cast<APawn>(OtherActor);
	if (PawnActor && PawnActor->IsPlayerControlled())
	{
		bPlayerInside = false;
		UE_LOG(LogTemp, Warning, TEXT("Player left possession zone."));
		
		// Notify the player's controller about this collided pawn (this)
		if (AController* Ctrl = PawnActor->GetController())
		{
			AHCTPlayerController* PC = Cast<AHCTPlayerController>(Ctrl);
			if (PC)
			{
				PC->NotifyCollidedPawn(nullptr);
			}
		}
	}
}

void AHCTPawn::MakePawnBigger()
{
	this->SetActorScale3D(this->GetActorScale3D() * 2.0f);
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, TEXT("MakePawnBigger called"));
	}
}

void AHCTPawn::MakePawnSmaller()
{
	this->SetActorScale3D(this->GetActorScale3D() * 0.5f);
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, TEXT("MakePawnSmaller called"));
	}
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

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MakePawnBiggerAction)
		{
			EnhancedInput->BindAction(MakePawnBiggerAction, ETriggerEvent::Triggered, this, &AHCTPawn::MakePawnBigger);
			UE_LOG(LogHoiChoTet2026, Warning, TEXT("HCTPawn: MakePawnBigger Action bound."));
		}
		if (MakePawnSmallerAction)
		{
			EnhancedInput->BindAction(MakePawnSmallerAction, ETriggerEvent::Triggered, this, &AHCTPawn::MakePawnSmaller);
			UE_LOG(LogHoiChoTet2026, Warning, TEXT("HCTPawn: MakePawnSmaller Action bound."));
		}
	}
}

