// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Spaceflight.h"
#include "ISpaceflightPawn.generated.h"

// Interface genérica de voo espacial. Qualquer pawn que a implemente
// pode ser usado pelo GameMode e pelo HUD sem conhecer a classe concreta.
UINTERFACE(MinimalAPI, BlueprintType)
class SPACEFLIGHT_API USpaceflightPawn : public UInterface
{
	GENERATED_BODY()
};

class SPACEFLIGHT_API ISpaceflightPawn
{
	GENERATED_IINTERFACE_BODY()

public:
	// Velocidade atual (unidades/s)
	UFUNCTION(BlueprintCallable, Category = "Spaceflight")
	virtual FVector GetFlightVelocity() const { return FVector::ZeroVector; }

	// Escalar da velocidade
	UFUNCTION(BlueprintCallable, Category = "Spaceflight")
	virtual float GetFlightSpeed() const { return 0.0f; }

	// Posicao absoluta no mundo (precisao LWC, double)
	UFUNCTION(BlueprintCallable, Category = "Spaceflight")
	virtual FVector GetFlightLocation() const { return FVector::ZeroVector; }

	// Rotacao atual
	UFUNCTION(BlueprintCallable, Category = "Spaceflight")
	virtual FRotator GetFlightRotation() const { return FRotator::ZeroRotator; }

	// Input de voo
	UFUNCTION(BlueprintCallable, Category = "Spaceflight")
	virtual void ApplyThrust(float Value) {}

	UFUNCTION(BlueprintCallable, Category = "Spaceflight")
	virtual void ApplyStrafeRight(float Value) {}

	UFUNCTION(BlueprintCallable, Category = "Spaceflight")
	virtual void ApplyStrafeUp(float Value) {}

	UFUNCTION(BlueprintCallable, Category = "Spaceflight")
	virtual void ApplyYaw(float Value) {}

	UFUNCTION(BlueprintCallable, Category = "Spaceflight")
	virtual void ApplyPitch(float Value) {}

	UFUNCTION(BlueprintCallable, Category = "Spaceflight")
	virtual void ApplyRoll(float Value) {}
};
