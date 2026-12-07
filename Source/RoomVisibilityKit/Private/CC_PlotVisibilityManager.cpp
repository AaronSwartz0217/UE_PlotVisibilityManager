#include "CC_PlotVisibilityManager.h"

#include "CC_RoomVisibilityController.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

ACC_PlotVisibilityManager::ACC_PlotVisibilityManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ACC_PlotVisibilityManager::BeginPlay()
{
	Super::BeginPlay();
	if (bApplyOnBeginPlay) ApplyPlot(StartPlotId);
}

const FCC_PlotZone* ACC_PlotVisibilityManager::FindPlot(FName PlotId) const
{
	return Plots.FindByPredicate([PlotId](const FCC_PlotZone& Plot) { return Plot.PlotId == PlotId; });
}

void ACC_PlotVisibilityManager::SetPlotEnabled(const FCC_PlotZone& Plot, bool bEnabled)
{
	for (ACC_RoomVisibilityController* Room : Plot.Rooms)
	{
		if (!IsValid(Room)) continue;
		if (bEnabled)
		{
			// 恢复轮询，由房间控制器按玩家位置自行判定进出。
			Room->SetAutomaticPlayerDetection(true);
		}
		else
		{
			// 先停轮询再隐藏，避免失活地块下一秒又把自己打开。
			Room->SetAutomaticPlayerDetection(false);
			Room->SetRoomActive(false);
		}
	}

	for (AActor* Actor : Plot.PlotActors)
	{
		if (IsValid(Actor)) Actor->SetActorHiddenInGame(!bEnabled);
	}

	if (!Plot.LevelName.IsNone())
	{
		FLatentActionInfo LatentInfo;
		if (bEnabled)
		{
			UGameplayStatics::LoadStreamLevel(this, Plot.LevelName, true, false, LatentInfo);
		}
		else if (bUnloadPreviousLevel)
		{
			UGameplayStatics::UnloadStreamLevel(this, Plot.LevelName, LatentInfo, false);
		}
	}
}

void ACC_PlotVisibilityManager::ApplyPlot(FName PlotId)
{
	if (PlotId.IsNone()) return;

	const FCC_PlotZone* Target = FindPlot(PlotId);
	if (!Target)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: plot '%s' not found, keep current plot '%s'."),
			*GetName(), *PlotId.ToString(), *ActivePlotId.ToString());
		return;
	}

	// 先关其他地块，再开目标地块，避免同一帧出现两个地块同时可见。
	for (const FCC_PlotZone& Plot : Plots)
	{
		if (Plot.PlotId != PlotId) SetPlotEnabled(Plot, false);
	}
	SetPlotEnabled(*Target, true);

	ActivePlotId = PlotId;
}

void ACC_PlotVisibilityManager::SetActivePlot(FName PlotId)
{
	if (PlotId == ActivePlotId) return;
	ApplyPlot(PlotId);
}

void ACC_PlotVisibilityManager::OnTeleportArrived(FName FromPlotId, FName ToPlotId)
{
	// 传送条件占位：后续接入传送门命中/落地事件时直接调用本函数。
	if (!CanEnterPlot(FromPlotId, ToPlotId)) return;
	ApplyPlot(ToPlotId);
}

bool ACC_PlotVisibilityManager::CanEnterPlot_Implementation(FName FromPlotId, FName ToPlotId)
{
	return true;
}