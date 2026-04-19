// Copyright (C) RenZhai.2023.All Rights Reserved.

using UnrealBuildTool;

public class MobyGame : ModuleRules
{
    public MobyGame(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"HeadMountedDisplay",
			"NavigationSystem",
			"AIModule",
			"SimpleScreenMove",
			"Landscape",
			"SimpleThread",
			"SlateCore",
			"SimpleDrawText",
			"SimpleNetChannel",
			"SimpleTextureHelper",
			"SimpleHTTP",
            "XmlParser",
			"MobaCommon",
			"SimpleActorBrowsing",
			"SimpleFileHelper",
			"SimplePopup",
			"SimpleRuntimeGamePrinting"
		});

		if (Target.bWithServerCode == true)//server
		{
			PublicDependencyModuleNames.AddRange(new string[]
			{
			});
		} else //client
		{
			PublicDependencyModuleNames.AddRange(new string[] 
			{
				"ImageWrapper",
				
			});
		}

    }

}
