// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/StaticMeshComponent.h"
#include "SpaceShip.generated.h"

UCLASS()
class SPACESIMCORE_API ASpaceShip : public APawn
{
	GENERATED_BODY()

public:
	ASpaceShip();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* RootScene;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* ShipMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UCameraComponent* Camera;

	UPROPERTY(EditAnywhere, Category = "Flight")
	float MaxSpeed = 2000.0f;

	UPROPERTY(EditAnywhere, Category = "Flight")
	float Acceleration = 500.0f;

	UPROPERTY(EditAnywhere, Category = "Flight")
	float RotationSpeed = 100.0f; // degrees per second

	UPROPERTY(EditAnywhere, Category = "Flight")
	float BoostMultiplier = 2.0f;

	UPROPERTY(EditAnywhere, Category = "Flight")
	float Drag = 0.98f; // per second damping

	UPROPERTY(VisibleAnywhere, Category = "State")
	FVector CurrentVelocity;

	UPROPERTY(VisibleAnywhere, Category = "State")
	FRotator CurrentRotation;

	// Input state
	float InputThrust = 0.0f;
	float InputStrafeRight = 0.0f;
	float InputStrafeUp = 0.0f;
	float InputYaw = 0.0f;
	float InputPitch = 0.0f;
	float InputRoll = 0.0f;

	bool bBoost = false;

	void ApplyThrust(float Value);
	void ApplyStrafeRight(float Value);
	void ApplyStrafeUp(float Value);
	void ApplyYaw(float Value);
	void ApplyPitch(float Value);
	void ApplyRoll(float Value);

	void UpdateFlight(float DeltaSeconds);
};
