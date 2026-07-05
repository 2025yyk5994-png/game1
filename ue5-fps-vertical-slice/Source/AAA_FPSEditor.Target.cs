using UnrealBuildTool;
using System.Collections.Generic;

public class AAA_FPSEditorTarget : TargetRules
{
    public AAA_FPSEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
        ExtraModuleNames.Add("AAA_FPS");
    }
}
