// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraComponent.h"
#include "Components/SceneComponent.h"
#include "HCTTeslaTower.generated.h"

class UCapsuleComponent;

UCLASS()
class HOICHOTET2026_API AHCTTeslaTower : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AHCTTeslaTower();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Components)
	USceneComponent* SceneRoot;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Effects)
	UNiagaraComponent* TeslaCoilEffect;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Effects)
	UNiagaraComponent* AreaEffect;
	
	// Make the collision component editable in the Blueprint editor and per-instance so it can be moved/scaled
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Components)
	UCapsuleComponent* CollisionComponent;
	
	bool bHasActivated = false;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void OnConstruction(const FTransform& Transform) override;
	
	UFUNCTION()
	virtual void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	virtual void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
