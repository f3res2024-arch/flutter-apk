using UnrealBuildTool;

public class NOVAFOOTBALL : ModuleRules
{
    public NOVAFOOTBALL(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core", "CoreUObject", "Engine", "InputCore",
            "EnhancedInput", "PhysicsCore", "UMG",
            "AIModule", "NavigationSystem"
        });
    }
}
