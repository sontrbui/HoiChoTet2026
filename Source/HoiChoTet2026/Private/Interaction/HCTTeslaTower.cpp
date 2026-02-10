// Fill out your copyright notice in the Description page of Project Settings.


#include "Interaction/HCTTeslaTower.h"

#include "NiagaraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"


// Sets default values
AHCTTeslaTower::AHCTTeslaTower()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	// Firstly, create root scene component so that we can still change the box collision relative position
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot); // or RootComponent = SceneRoot;
	
	// Create a Niagara component for Tesla coil effect and attach to root
	TeslaCoilEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Tesla Coil Effect"));
	TeslaCoilEffect->SetupAttachment(SceneRoot);
	
	// Create a Niagara component for area effect and attach to root
	AreaEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Area Effect"));
	AreaEffect->SetupAttachment(SceneRoot);
	
	// Create, parent, and configure box collision component
	CollisionComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CollisionBox"));
	CollisionComponent->SetupAttachment(RootComponent);
	CollisionComponent->SetCapsuleRadius(50.0f);
	CollisionComponent->SetCapsuleHalfHeight(100.0f);
	CollisionComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionComponent->SetCollisionObjectType(ECC_WorldDynamic);
	CollisionComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	CollisionComponent->SetGenerateOverlapEvents(true);
}

// Called when the game starts or when spawned
void AHCTTeslaTower::BeginPlay()
{
	Super::BeginPlay();
	
	CollisionComponent->OnComponentBeginOverlap.AddDynamic(this, &AHCTTeslaTower::OnOverlapBegin);
}

void AHCTTeslaTower::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	if (AreaEffect != nullptr)
	{
		AreaEffect->SetFloatParameter(FName("Radius"), CollisionComponent->GetUnscaledCapsuleRadius());
		AreaEffect->SetFloatParameter(FName("Height"), CollisionComponent->GetUnscaledCapsuleHalfHeight());
		AreaEffect->SetColorParameter(FName("Color"), FLinearColor::FromSRGBColor(FColor(155, 10, 255)));
	}
}

// Called every frame
void AHCTTeslaTower::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (bHasActivated)
	{
		if (const APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
		{
			const APawn* PlayerPawn = PC->GetPawn();
			if ( PlayerPawn && TeslaCoilEffect)
			{
				TeslaCoilEffect->SetVariablePosition(FName("PositionTarget"), PlayerPawn->GetActorLocation());
			}
		}
	}
}


void AHCTTeslaTower::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// Only care about pawns
	APawn* OverlappedPawn = Cast<APawn>(OtherActor);
	if (!OverlappedPawn)
	{
		return;
	}

	// Get the local player controller and its currently possessed pawn
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
	{
		APawn* PossessedPawn = PC->GetPawn();

		// If the overlapped pawn is the one currently possessed by the player, ignore
		if (PossessedPawn && PossessedPawn == OverlappedPawn)
		{
			bHasActivated = true;
		}
	}
}

void AHCTTeslaTower::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	bHasActivated = false;
}
