#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CC_PlotVisibilityManager.generated.h"

class ACC_RoomVisibilityController;

/** 一个地块（A / B）的分组：房间控制器 + 地块级散件 + 可选流送关卡。 */
USTRUCT(BlueprintType)
struct FCC_PlotZone
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite) FName PlotId;
	/** 该地块内的房间控制器；地块失活时统一停轮询并隐藏。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<TObjectPtr<ACC_RoomVisibilityController>> Rooms;
	/** 不属于任何房间的地块级细节（走廊、天空盒装饰、地块专属特效等）。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<TObjectPtr<AActor>> PlotActors;
	/** 可选：该地块对应的流送关卡短名；留空则只做可见性切换，不触碰关卡流送。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FName LevelName;
};

/**
 * 地块可见性管理器（A / B 地块切换）——UE 5.4.4 源码版。
 *
 * 当前阶段：切换入口是 SetActivePlot（可由按钮映射或蓝图直接调用）。
 * 传送条件占位：传送系统接入后改调 OnTeleportArrived，由 CanEnterPlot 决定是否放行；
 * 届时不需要改动本类内部逻辑，也不影响地块内房间剔除与距离剔除。
 */
UCLASS(Blueprintable)
class ROOMVISIBILITYKIT_API ACC_PlotVisibilityManager : public AActor
{
	GENERATED_BODY()
public:
	ACC_PlotVisibilityManager();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Plot Setup") TArray<FCC_PlotZone> Plots;

	/** 开局地块，默认 A。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Plot Setup") FName StartPlotId = TEXT("A");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Plot Setup") bool bApplyOnBeginPlay = true;

	/** 切换后是否卸载上一个地块的流送关卡；仅在 LevelName 非空时生效。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Plot Setup") bool bUnloadPreviousLevel = true;

	UPROPERTY(BlueprintReadOnly, Transient, Category="Plot State") FName ActivePlotId;

	/** 直接切换地块（按钮映射阶段 / 编辑器调试用）。 */
	UFUNCTION(BlueprintCallable, Category="Plot Control") void SetActivePlot(FName PlotId);

	/**
	 * 传送到达入口（占位）。
	 * 未来由传送门命中/落地事件调用，参数为来源地块与目标地块；
	 * 内部按 CanEnterPlot 判定后切换，当前不依赖任何按键。
	 */
	UFUNCTION(BlueprintCallable, Category="Plot Control") void OnTeleportArrived(FName FromPlotId, FName ToPlotId);

	/** 特殊条件占位：返回 false 则拒绝本次传送切换，默认放行。 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Plot Control")
	bool CanEnterPlot(FName FromPlotId, FName ToPlotId);
	virtual bool CanEnterPlot_Implementation(FName FromPlotId, FName ToPlotId);

	UFUNCTION(BlueprintPure, Category="Plot Control") FName GetActivePlotId() const { return ActivePlotId; }

protected:
	virtual void BeginPlay() override;

private:
	void ApplyPlot(FName PlotId);
	void SetPlotEnabled(const FCC_PlotZone& Plot, bool bEnabled);
	const FCC_PlotZone* FindPlot(FName PlotId) const;
};