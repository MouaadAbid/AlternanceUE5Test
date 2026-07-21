using UnrealBuildTool;

public class AlternanceUE5TestEditorTarget : TargetRules
{
	public AlternanceUE5TestEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
		ExtraModuleNames.Add("AlternanceUE5Test");
	}
}
