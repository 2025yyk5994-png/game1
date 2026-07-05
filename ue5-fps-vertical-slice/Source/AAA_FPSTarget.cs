using UnrealBuildTool;
using System.Collections.Generic;

public class AAA_FPSTarget : TargetRules
{
    public AAA_FPSTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
        ExtraModuleNames.Add("AAA_FPS");
    }
}
