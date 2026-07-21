using UnrealBuildTool;

public class AlternanceUE5TestTarget : TargetRules
{
	public AlternanceUE5TestTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
		ExtraModuleNames.Add("AlternanceUE5Test");
	}
}
