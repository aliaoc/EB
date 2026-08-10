using UnrealBuildTool;
using System.Collections.Generic;

public class BoundaryEchoTarget : TargetRules
{
    public BoundaryEchoTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("BoundaryEcho");
    }
}
