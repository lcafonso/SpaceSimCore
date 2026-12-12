// Copyright Epic Games, Inc. All Rights Reserved.

#include "SpaceScaleValidator.h"
#include "SpaceTestMarker.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "DrawDebugHelpers.h"

ASpaceScaleValidator::ASpaceScaleValidator()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ASpaceScaleValidator::BeginPlay()
{
	Super::BeginPlay();

	if (bAutoSpawn)
	{
		SpawnMarkers();
	}

	ValidateLWCPrecision();
}

void ASpaceScaleValidator::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

ASpaceTestMarker* ASpaceScaleValidator::CreateMarker(float DistanceKm, int32 Index)
{
	if (!GetWorld())
	{
		return nullptr;
	}

	const FVector SpawnLocation = GetActorLocation() + MarkerDirection * DistanceKm * 1000.0f;
	const FRotator SpawnRotation = FRotator::ZeroRotator;

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = GetInstigator();
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	FString MarkerName = FString::Printf(TEXT("SpaceMarker_%dkm"), FMath::TruncToInt(DistanceKm));
	ASpaceTestMarker* Marker = GetWorld()->SpawnActor<ASpaceTestMarker>(SpawnLocation, SpawnRotation, SpawnParams);
	if (Marker)
	{
		Marker->SetActorLabel(MarkerName);
		Marker->DistanceKm = DistanceKm;
		Marker->Direction = MarkerDirection;
		Marker->SetFolderPath(TEXT("SpaceTest"));
	}

	return Marker;
}

void ASpaceScaleValidator::SpawnMarkers()
{
	ClearMarkers();

	Markers.Reserve(MarkerDistancesKm.Num());
	for (int32 i = 0; i < MarkerDistancesKm.Num(); ++i)
	{
		ASpaceTestMarker* Marker = CreateMarker(MarkerDistancesKm[i], i);
		if (Marker)
		{
			Markers.Add(Marker);
		}
	}

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Green,
			FString::Printf(TEXT("SpaceScaleValidator: %d marcadores de escala criados."), Markers.Num()));
	}

	UE_LOG(LogTemp, Log, TEXT("SpaceScaleValidator: Marcadores criados nas distâncias (km): %s"),
		*FString::JoinBy(MarkerDistancesKm, TEXT(", "), [](float D) { return FString::Printf(TEXT("%.0f"), D); }));
}

void ASpaceScaleValidator::ClearMarkers()
{
	for (ASpaceTestMarker* Marker : Markers)
	{
		if (Marker && !Marker->IsPendingKill())
		{
			Marker->Destroy();
		}
	}
	Markers.Empty();
}

void ASpaceScaleValidator::ValidateLWCPrecision() const
{
	const FVector PosDouble = GetActorWorldPositionDouble();
	const FVector PosFloat = GetActorWorldPositionFloat();
	const float ErrorUnits = GetPrecisionErrorUnits();
	const float ErrorKm = GetPrecisionErrorKm();

	FString Msg = FString::Printf(
		TEXT("LWC Precisão na posição (%s):\n  Double (LWC): X=%.6f Y=%.6f Z=%.6f\n  Float truncado: X=%.6f Y=%.6f Z=%.6f\n  Erro absoluto: %.6f unidades (%.6f km)"),
		*GetActorLabel(),
		PosDouble.X, PosDouble.Y, PosDouble.Z,
		PosFloat.X, PosFloat.Y, PosFloat.Z,
		ErrorUnits, ErrorKm);

	UE_LOG(LogTemp, Log, TEXT("%s"), *Msg);

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, ErrorKm > 0.001f ? FColor::Orange : FColor::Green,
			FString::Printf(TEXT("LWC Erro de precisão: %.6f km"), ErrorKm));
	}
}

FVector ASpaceScaleValidator::GetActorWorldPositionDouble() const
{
	return GetActorLocation(); // FVector é double em UE5 com LWC
}

FVector ASpaceScaleValidator::GetActorWorldPositionFloat() const
{
	const FVector Pos = GetActorLocation();
	return FVector(
		static_cast<float>(Pos.X),
		static_cast<float>(Pos.Y),
		static_cast<float>(Pos.Z));
}

float ASpaceScaleValidator::GetPrecisionErrorUnits() const
{
	const FVector PosDouble = GetActorWorldPositionDouble();
	const FVector PosFloat = GetActorWorldPositionFloat();
	return FVector::Dist(PosDouble, PosFloat);
}

float ASpaceScaleValidator::GetPrecisionErrorKm() const
{
	return GetPrecisionErrorUnits() / 1000.0f;
}
