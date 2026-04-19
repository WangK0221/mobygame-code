// Copyright (C) RenZhai.2023.All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;
//https://www.cnblogs.com/jackchiang/p/4683469.html
//https://www.52vr.com/extDoc/ue4/CHN/Platforms/Linux/GettingStarted/index.html
public class MobyGameServerTarget : TargetRules
{
	public MobyGameServerTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Server;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		ExtraModuleNames.Add("MobyGame");
	}
}