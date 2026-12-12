// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "SpaceSimCommon.h"
#include "SpaceSimTypes.generated.h"

// --- Estados de voo / nave ---
UENUM(BlueprintType)
enum class EShipState : uint8
{
	Docked,
	InSpace,
	Atmosphere,
	Landed
};

// --- Tags de gameplay partilhadas ---
USTRUCT()
struct SPACESIMCOMMON_API FSpaceSimTags
{
	GENERATED_BODY()

	static const FTagContainer& GetFlightTags();
	static const FTagContainer& GetCelestialTags();
};

// --- Resultado de validacao de precisao LWC ---
USTRUCT(BlueprintType)
struct SPACESIMCOMMON_API FLWCValidationResult
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsValid = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ErrorKm = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Message;
};
