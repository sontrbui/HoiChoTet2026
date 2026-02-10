// Source/HoiChoTet2026/PCHoiChoTet.cpp

#include "HoiChoTet2026/Public/Framework/HCTPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "HoiChoTet2026/Public/Framework/HCTHUD.h"
#include "Blueprint/UserWidget.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "HoiChoTet2026/HoiChoTet2026.h"
#include "InputMappingContext.h"
#include "GameTag/PawnGameTag.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerStart.h"
#include "HoiChoTet2026/Public/Framework/HCTPawn.h"

void AHCTPlayerController::BeginPlay()
{
	Super::BeginPlay();
	check(GEngine != nullptr);

	AHCTHUD* HUDHoiChoTet = Cast<AHCTHUD>(GetHUD());
	if (!HUDHoiChoTet)
	{
		UE_LOG(LogTemp, Warning, TEXT("PCHoiChoTet: HUD is not AHUDHoiChoTet."));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("PCHoiChoTet: HUD is AHUDHoiChoTet."));
	}

	// Take widget instance form HUD and add to viewport.
	PCOwnedWidgetInstance = HUDHoiChoTet->GetHUDWidgetInstance();
	if (PCOwnedWidgetInstance)
	{
		PCOwnedWidgetInstance->AddToViewport();
		UE_LOG(LogTemp, Warning, TEXT("PCHoiChoTet: Widget instance added to viewport."));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("PCHoiChoTet: Failed to create widget instance."));
	}
	
	// add input mapping context
	// Add mapping context to Enhanced Input subsystem
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (PossessMappingContext)
		{
			Subsystem->AddMappingContext(PossessMappingContext, 0);
		}
	}
	
	// possess the nearest pawn from player start
	// PossesNearestPawns();
}

void AHCTPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
	{
		if (MoveAction)
		{
			EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AHCTPlayerController::Move);
			UE_LOG(LogHoiChoTet2026, Warning, TEXT("PCHoiChoTet: Move Action."));
		}
		if (LookAction)
		{
			EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AHCTPlayerController::Look);
			UE_LOG(LogHoiChoTet2026, Warning, TEXT("PCHoiChoTet: Look Action."));
		}
		if (PossessToggleAction)
		{
			EnhancedInput->BindAction(PossessToggleAction, ETriggerEvent::Started, this, &AHCTPlayerController::ToggleBoxOverlappedPossess);
			UE_LOG(LogHoiChoTet2026, Warning, TEXT("PCHoiChoTet: Possess Action."));
		}
		
	}
}

void AHCTPlayerController::Move(const FInputActionValue& Value)
{
	const FVector2D MovementValue = Value.Get<FVector2D>();
	if (APawn* CurrentPawn = GetPawn())
	{
		// Use controller yaw only so movement is relative to where the controller is facing
		const FRotator YawRotation(0.f, GetControlRotation().Yaw, 0.f);
		const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		
		// Add movement in right and forward directions
		CurrentPawn->AddMovementInput(Right, MovementValue.X);
		CurrentPawn->AddMovementInput(Forward, MovementValue.Y);
	}
}

void AHCTPlayerController::Look(const FInputActionValue& Value)
{
	const FVector2D LookAxis = Value.Get<FVector2D>();
	if (APawn* CurrentPawn = GetPawn())
	{
		CurrentPawn->AddControllerYawInput(LookAxis.X);
		CurrentPawn->AddControllerPitchInput(LookAxis.Y);
	}
}

AHCTPawn* AHCTPlayerController::FindNearestPossessablePawn(TArray<AHCTPawn*>& Pawns)
{
	AHCTPawn* NearestPawn = nullptr;
	float NearestDistanceSq = FLT_MAX;
	FVector CurrentLocation = FVector::ZeroVector;

	UWorld* World = GetWorld();
	if (!World)
	{
		UE_LOG(LogTemp, Warning, TEXT("FindNearestPossessablePawn: World is null."));
		return nullptr;
	}
	else
	{
		TArray<AActor*> FoundStarts;
		UGameplayStatics::GetAllActorsOfClass(World, APlayerStart::StaticClass(), FoundStarts);
		if (FoundStarts.Num() > 0 && FoundStarts[0])
		{
			CurrentLocation = FoundStarts[0]->GetActorLocation();
		}
	}

	for (AHCTPawn* P : Pawns)
	{
		if (!P) continue;

		const float DistanceSq = FVector::DistSquared(CurrentLocation, P->GetActorLocation());
		if (DistanceSq < NearestDistanceSq)
		{
			NearestDistanceSq = DistanceSq;
			NearestPawn = P;
		}
	}

	return NearestPawn;
}

void AHCTPlayerController::PossesNearestPawns()
{
	TArray<AHCTPawn*> PossessablePawns;
	PossessablePawns.Empty();
	
	UWorld* World = GetWorld();
	if (!World)
	{
		UE_LOG(LogTemp, Warning, TEXT("GatherPossessablePawns: World is null."));
		return;
	}
	
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(World, AHCTPawn::StaticClass(), FoundActors);
	
	for (AActor* Actor : FoundActors)
	{
		if (!Actor) continue;
		
		AHCTPawn* HCTPawn = Cast<AHCTPawn>(Actor);
		if (HCTPawn)
		{
			if (HCTPawn->PawnGameTag.HasTagExact(Pawn_Possessable))
			PossessablePawns.Add(HCTPawn);
			UE_LOG(LogTemp, Warning, TEXT("GatherPossessablePawns: Added possessable pawn %s."), *HCTPawn->GetName());
		}
	}
	
	if (!PossessablePawns.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("GatherPossessablePawns: Total possessable pawns found: %d."), PossessablePawns.Num());
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("GatherPossessablePawns: No possessable pawns found."));
		return;
	}
	
	AHCTPawn* NearestPawn = FindNearestPossessablePawn(PossessablePawns);
	if (NearestPawn)
	{
		Possess(NearestPawn);
	}
}


void AHCTPlayerController::ToggleBoxOverlappedPossess()
{
	if (CollidedPawnCandidate)
	{
		APawn* CurrentPawn = GetPawn();
		if (CurrentPawn)
		{
			Possess(CollidedPawnCandidate);
			if (GEngine)
			{
				const FString Msg = FString::Printf(TEXT("Player possessed new pawn: %s."), *CollidedPawnCandidate->GetName());
				GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, Msg);
			}
			
			// Switch pointer to the previously possessed pawn
			CollidedPawnCandidate = Cast<AHCTPawn>(CurrentPawn);
		}
	}
	
}

void AHCTPlayerController::NotifyCollidedPawn(AHCTPawn* CollidedPawn)
{
	CollidedPawnCandidate = CollidedPawn;
}