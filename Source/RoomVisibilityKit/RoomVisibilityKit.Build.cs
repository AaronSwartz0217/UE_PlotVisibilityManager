using UnrealBuildTool;

public class RoomVisibilityKit : ModuleRules
{
	public RoomVisibilityKit(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Niagara"
		});

		// UE 5.4.4 源码版：Cascade 组件仍在 Engine 模块内，无需单独依赖；
		// 编辑器收集逻辑只用到 Engine/CoreUObject 的 TActorIterator 与 MarkPackageDirty，由 WITH_EDITOR 隔离。
	}
}