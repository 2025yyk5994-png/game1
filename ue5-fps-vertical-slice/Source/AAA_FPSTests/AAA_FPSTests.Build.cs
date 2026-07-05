using UnrealBuildTool;

public class AAA_FPSTests : ModuleRules
{
    public AAA_FPSTests(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "AAA_FPS"
        });
    }
}
