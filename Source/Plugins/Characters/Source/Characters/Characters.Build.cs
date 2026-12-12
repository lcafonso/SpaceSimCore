// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Characters : ModuleRules
{
	public Characters(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" });
		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
