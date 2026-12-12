// Copyright Epic Games, Inc. All Rights Reserved.

#include "SpaceShip.h"
#include "Components/InputComponent.h"
#include "GameFramework/PlayerController.h"

ASpaceShip::ASpaceShip()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PrePhysics;

	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	RootComponent = RootScene;

	ShipMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShipMesh"));
	ShipMesh->SetupAttachment(RootScene);

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootScene);
	CameraBoom->TargetArmLength = 500.0f;
	CameraBoom->bUsePawnControlRotation = false;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	Camera->bUsePawnControlRotation = false;

	AutoPossessPlayer = EAutoReceiveInput::Player0;
}

void ASpaceShip::BeginPlay()
{
	Super::BeginPlay();

	CurrentVelocity = FVector::ZeroVector;
	CurrentRotation = GetActorRotation();
}

void ASpaceShip::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	UpdateFlight(DeltaSeconds);
}

void ASpaceShip::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis("MoveForward", this, &ASpaceShip::ApplyThrust);
	PlayerInputComponent->BindAxis("StrafeRight", this, &ASpaceShip::ApplyStrafeRight);
	PlayerInputComponent->BindAxis("StrafeUp", this, &ASpaceShip::ApplyStrafeUp);
	PlayerInputComponent->BindAxis("Turn", this, &ASpaceShip::ApplyYaw);
	PlayerInputComponent->BindAxis("LookUp", this, &ASpaceShip::ApplyPitch);
	PlayerInputComponent->BindAxis("Roll", this, &ASpaceShip::ApplyRoll);
}

void ASpaceShip::ApplyThrust(float Value)
{
	InputThrust = FMath::Clamp(Value, -1.0f, 1.0f);
}

void ASpaceShip::ApplyStrafeRight(float Value)
{
	InputStrafeRight = FMath::Clamp(Value, -1.0f, 1.0f);
}

void ASpaceShip::ApplyStrafeUp(float Value)
{
	InputStrafeUp = FMath::Clamp(Value, -1.0f, 1.0f);
}

void ASpaceShip::ApplyYaw(float Value)
{
	InputYaw = FMath::Clamp(Value, -1.0f, 1.0f);
}

void ASpaceShip::ApplyPitch(float Value)
{
	InputPitch = FMath::Clamp(Value, -1.0f, 1.0f);
}

void ASpaceShip::ApplyRoll(float Value)
{
	InputRoll = FMath::Clamp(Value, -1.0f, 1.0f);
}

void ASpaceShip::UpdateFlight(float DeltaSeconds)
{
	float SpeedMultiplier = bBoost ? BoostMultiplier : 1.0f;

	FRotator DeltaRot(
		InputPitch * RotationSpeed * DeltaSeconds,
		InputYaw * RotationSpeed * DeltaSeconds,
		InputRoll * RotationSpeed * DeltaSeconds
	);

	CurrentRotation += DeltaRot;
	CurrentRotation.Normalize();

	SetActorRotation(CurrentRotation);

	FVector LocalMove = FVector(InputThrust, InputStrafeRight, InputStrafeUp) * SpeedMultiplier;

	if (LocalMove.SizeSquared() > 0.0001f)
	{
		FVector MoveDirection = GetActorTransform().TransformVectorNoScale(LocalMove);
		MoveDirection.Normalize();

		FVector TargetVelocity = MoveDirection * MaxSpeed * SpeedMultiplier;
		CurrentVelocity = FMath::VInterpConstantTo(CurrentVelocity, TargetVelocity, DeltaSeconds, Acceleration * SpeedMultiplier);
	}
	else
	{
		CurrentVelocity *= FMath::Pow(Drag, DeltaSeconds);
	}

	SetActorLocation(GetActorLocation() + CurrentVelocity * DeltaSeconds, true);
}

// --- Implementacao da interface ISpaceflightPawn ---

FVector ASpaceShip::GetFlightVelocity() const
{
	return GetVelocity();
}

float ASpaceShip::GetFlightSpeed() const
{
	return GetVelocity().Size();
}

FVector ASpaceShip::GetFlightLocation() const
{
	return GetActorLocation();
}

FRotator ASpaceShip::GetFlightRotation() const
{
	return GetActorRotation();
}

void ASpaceShip::ApplyThrust(float Value)
{
	InputThrust = FMath::Clamp(Value, -1.0f, 1.0f);
}

void ASpaceShip::ApplyStrafeRight(float Value)
{
	InputStrafeRight = FMath::Clamp(Value, -1.0f, 1.0f);
}

void ASpaceShip::ApplyStrafeUp(float Value)
{
	InputStrafeUp = FMath::Clamp(Value, -1.0f, 1.0f);
}

void ASpaceShip::ApplyYaw(float Value)
{
	InputYaw = FMath::Clamp(Value, -1.0f, 1.0f);
}

void ASpaceShip::ApplyPitch(float Value)
{
	InputPitch = FMath::Clamp(Value, -1.0f, 1.0f);
}

void ASpaceShip::ApplyRoll(float Value)
{
	InputRoll = FMath::Clamp(Value, -1.0f, 1.0f);
}
