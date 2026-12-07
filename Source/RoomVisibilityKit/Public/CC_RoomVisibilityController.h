#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CC_RoomVisibilityController.generated.h"

class UBoxComponent;
class USceneComponent;
class ALight;

/**
 * 区域剔除控制器（Room Visibility Controller）——UE 5.4.4 源码版。
 * 玩家进入 TriggerBox 时显示本区域内部家具/细节/灯光/特效，离开时隐藏。
 * 单机逻辑：只检查 Player0 Pawn。
 * 直接作为 Blueprint 父类使用（BP_RoomVisibility / BP_门控渲染分组 即继承自该类）。
 *
 * 说明：只改隐藏状态、灯光组件可见性、粒子激活状态与可选 Tick；
 * 碰撞、导航、Actor 变换一律不动，可安全用于家具与装饰。
 */
UCLASS(Blueprintable)
class ROOMVISIBILITYKIT_API ACC_RoomVisibilityController : public AActor
{
	GENERATED_BODY()
public:
	ACC_RoomVisibilityController();

	/** 触发范围，根组件。按房间大小调整 Extent。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Room Setup") TObjectPtr<UBoxComponent> TriggerBox;

	/** 需要随房间开关的普通 Actor（家具、装饰、静态网格等）。 */
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category="Room Setup") TArray<TObjectPtr<AActor>> InteriorActors;
	/** 需要开关的灯光。 */
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category="Room Setup") TArray<TObjectPtr<ALight>> RoomLights;
	/** 需要开关的 Niagara/Cascade 特效 Actor。 */
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category="Room Setup") TArray<TObjectPtr<AActor>> RoomEffects;

	/** 勾选后使用 BoxActors/BoxLights/BoxEffects，而不是上面三个手动列表。 */
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category="Room Setup")
	bool bUseBoxSelection = false;

	/** 编辑器里收集 TriggerBox 范围内可剔除的 Actor（会跳过已被其他控制器占用的目标）。 */
	UFUNCTION(CallInEditor, Category="Room Setup")
	void CollectActorsInsideBox();

	UPROPERTY(VisibleInstanceOnly, Category="Room Setup") TArray<TObjectPtr<AActor>> BoxActors;
	UPROPERTY(VisibleInstanceOnly, Category="Room Setup") TArray<TObjectPtr<ALight>> BoxLights;
	UPROPERTY(VisibleInstanceOnly, Category="Room Setup") TArray<TObjectPtr<AActor>> BoxEffects;

	/** 只给可以安全停 Tick 的装饰 Actor 开启；碰撞永远不会被修改。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Room Setup") bool bManageInteriorActorTick = false;

	/** 是否自动按玩家位置检测进出。被 DoorVisibilityManager 接管时应关闭。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Room Setup") bool bAutomaticPlayerDetection = true;

	UFUNCTION(BlueprintCallable, Category="Room Control") void SetAutomaticPlayerDetection(bool bEnabled);

	UPROPERTY(BlueprintReadOnly, Transient, Category="Room State") bool bRoomActive = true;

	UFUNCTION(BlueprintCallable, Category="Room Control") void SetRoomActive(bool bActive);

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
	struct FActorState { bool Hidden = false; bool Tick = false; };
	TMap<TWeakObjectPtr<AActor>, FActorState> ActorStates;
	TMap<TWeakObjectPtr<USceneComponent>, bool> LightStates;
	TMap<TWeakObjectPtr<UActorComponent>, bool> EffectStates;
	FTimerHandle PollTimer;
	bool bApplied = false;

	void RefreshPlayerOverlap();
	void ApplyActorVisibility(AActor* Target, bool bActive, bool bManageTick);
};