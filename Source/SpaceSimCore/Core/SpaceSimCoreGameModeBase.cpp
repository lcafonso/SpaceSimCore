// Copyright Epic Games, Inc. All Rights Reserved.

#include "SpaceSimCoreGameModeBase.h"
#include "Ship/SpaceShip.h"
#include "UI/SpaceHUD.h"

ASpaceSimCoreGameModeBase::ASpaceSimCoreGameModeBase()
{
	DefaultPawnClass = ASpaceShip::StaticClass();
	HUDClass = ASpaceHUD::StaticClass();
}
