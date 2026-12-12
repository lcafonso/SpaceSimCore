// Copyright Epic Games, Inc. All Rights Reserved.

#include "SpaceSimCoreGameModeBase.h"
#include "Ship/SpaceShip.h"
#include "UI/SpaceHUD.h"
#include "ISpaceflightPawn.h"

ASpaceSimCoreGameModeBase::ASpaceSimCoreGameModeBase()
{
	// Mantem compatibilidade com o projeto atual; pode ser sobrescrito por FlightPawnClass
	DefaultPawnClass = ASpaceShip::StaticClass();
	HUDClass = ASpaceHUD::StaticClass();
}

ISpaceflightPawn* ASpaceSimCoreGameModeBase::GetFlightPawnInterface() const
{
	if (APawn* Pawn = GetWorld()->GetFirstPlayerController()->GetPawn())
	{
		return Cast<ISpaceflightPawn>(Pawn);
	}
	return nullptr;
}
