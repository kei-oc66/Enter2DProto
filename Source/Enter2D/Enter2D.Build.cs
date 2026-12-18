// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Enter2D : ModuleRules
{
	public Enter2D(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",
			"Paper2D"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Enter2D",
			"Enter2D/Variant_Platforming",
			"Enter2D/Variant_Platforming/Animation",
			"Enter2D/Variant_Combat",
			"Enter2D/Variant_Combat/AI",
			"Enter2D/Variant_Combat/Animation",
			"Enter2D/Variant_Combat/Gameplay",
			"Enter2D/Variant_Combat/Interfaces",
			"Enter2D/Variant_Combat/UI",
			"Enter2D/Variant_SideScrolling",
			"Enter2D/Variant_SideScrolling/AI",
			"Enter2D/Variant_SideScrolling/Gameplay",
			"Enter2D/Variant_SideScrolling/Interfaces",
			"Enter2D/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
