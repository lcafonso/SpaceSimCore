// Copyright Epic Games, Inc. All Rights Reserved.

#include "ShipsModule.h"

DEFINE_LOG_CATEGORY(LogShips);

void FShipsModule::StartupModule()
{
	UE_LOG(LogShips, Log, TEXT("Ships module started."));
}

void FShipsModule::ShutdownModule()
{
	UE_LOG(LogShips, Log, TEXT("Ships module shut down."));
}
