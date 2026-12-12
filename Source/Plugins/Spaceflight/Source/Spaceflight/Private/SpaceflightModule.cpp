// Copyright Epic Games, Inc. All Rights Reserved.

#include "SpaceflightModule.h"

DEFINE_LOG_CATEGORY(LogSpaceflight);

void FSpaceflightModule::StartupModule()
{
	UE_LOG(LogSpaceflight, Log, TEXT("Spaceflight module started."));
}

void FSpaceflightModule::ShutdownModule()
{
	UE_LOG(LogSpaceflight, Log, TEXT("Spaceflight module shut down."));
}
