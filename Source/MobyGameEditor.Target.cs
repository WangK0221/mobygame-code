// Copyright (C) RenZhai.2023.All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class MobyGameEditorTarget : TargetRules
{
	public MobyGameEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		ExtraModuleNames.Add("MobyGame");

        //if (!GlobalDefinitions.Contains("PLATFORM_PROJECT"))
        //{
        //    GlobalDefinitions.Add("PLATFORM_PROJECT");
        //}
    }
}