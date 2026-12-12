// Copyright Epic Games, Inc. All Rights Reserved.

#include "CharactersModule.h"

DEFINE_LOG_CATEGORY(LogCharacters);

void FCharactersModule::StartupModule()
{
	UE_LOG(LogCharacters, Log, TEXT("Characters module started."));
}

void FCharactersModule::ShutdownModule()
{
	UE_LOG(LogCharacters, Log, TEXT("Characters module shut down."));
}
