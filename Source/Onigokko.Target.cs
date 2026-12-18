using UnrealBuildTool;

public class OnigokkoTarget : TargetRules
{
    public OnigokkoTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
        ExtraModuleNames.Add("Onigokko");
    }
}
