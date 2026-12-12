// Copyright Epic Games, Inc. All Rights Reserved.

#include "DialogueModule.h"

DEFINE_LOG_CATEGORY(LogDialogue);

void FDialogueModule::StartupModule()
{
	UE_LOG(LogDialogue, Log, TEXT("Dialogue module started."));
}

void FDialogueModule::ShutdownModule()
{
	UE_LOG(LogDialogue, Log, TEXT("Dialogue module shut down."));
}
