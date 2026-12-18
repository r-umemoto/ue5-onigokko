using UnrealBuildTool;

public class OnigokkoEditorTarget : TargetRules
{
    public OnigokkoEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
        ExtraModuleNames.Add("Onigokko");
    }
}
