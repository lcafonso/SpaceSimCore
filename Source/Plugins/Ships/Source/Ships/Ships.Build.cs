// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Ships : ModuleRules
{
	public Ships(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "Spaceflight" });
		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
