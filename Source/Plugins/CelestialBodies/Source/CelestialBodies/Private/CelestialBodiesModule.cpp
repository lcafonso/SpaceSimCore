// Copyright Epic Games, Inc. All Rights Reserved.

#include "CelestialBodiesModule.h"

DEFINE_LOG_CATEGORY(LogCelestialBodies);

void FCelestialBodiesModule::StartupModule()
{
	UE_LOG(LogCelestialBodies, Log, TEXT("CelestialBodies module started."));
}

void FCelestialBodiesModule::ShutdownModule()
{
	UE_LOG(LogCelestialBodies, Log, TEXT("CelestialBodies module shut down."));
}
