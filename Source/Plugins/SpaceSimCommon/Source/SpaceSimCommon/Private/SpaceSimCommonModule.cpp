// Copyright Epic Games, Inc. All Rights Reserved.

#include "SpaceSimCommonModule.h"

DEFINE_LOG_CATEGORY(LogSpaceSimCommon);

void FSpaceSimCommonModule::StartupModule()
{
	UE_LOG(LogSpaceSimCommon, Log, TEXT("SpaceSim Common module started."));
}

void FSpaceSimCommonModule::ShutdownModule()
{
	UE_LOG(LogSpaceSimCommon, Log, TEXT("SpaceSim Common module shut down."));
}
