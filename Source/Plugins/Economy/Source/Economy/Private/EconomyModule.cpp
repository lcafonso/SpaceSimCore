// Copyright Epic Games, Inc. All Rights Reserved.

#include "EconomyModule.h"

DEFINE_LOG_CATEGORY(LogEconomy);

void FEconomyModule::StartupModule()
{
	UE_LOG(LogEconomy, Log, TEXT("Economy module started."));
}

void FEconomyModule::ShutdownModule()
{
	UE_LOG(LogEconomy, Log, TEXT("Economy module shut down."));
}
