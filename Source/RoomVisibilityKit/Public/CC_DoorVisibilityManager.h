#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CC_DoorVisibilityManager.generated.h"

class ACC_InteractiveDoubleDoor;
class ACC_RoomVisibilityController;

/** 一个“房间 + 门 + 可见性控制器”的分组。Center/HalfExtent 用于判断玩家当前所在房间。 */
USTRUCT(BlueprintType)
struct FCC_DoorVisibilityZone
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite) FName RoomId;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<ACC_InteractiveDoubleDoor> Door;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TObjectPtr<ACC_RoomVisibilityController> Visibility;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FVector Center = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FVector HalfExtent = FVector(500, 900, 400);
};

/**
 * 门控渲染管理器（可选）——UE 5.4.4 源码版。
 * 同时只显示玩家所在房间；门开着时显示门两侧；走廊/外部细节在门开或不在任何房间时显示。
 */
UCLASS(Blueprintable)
class ROOMVISIBILITYKIT_API ACC_DoorVisibilityManager : public AActor
{
	GENERATED_BODY()
public:
	ACC_DoorVisibilityManager();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Render Zones") TArray<FCC_DoorVisibilityZone> Rooms;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Render Zones") TObjectPtr<ACC_RoomVisibilityController> ExteriorDetails;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Render Zones") bool bOptimizationEnabled = true;

	UPROPERTY(BlueprintReadOnly, Transient, Category="Render State") int32 OccupiedRoom = INDEX_NONE;

	UFUNCTION(BlueprintCallable, Category="Render Zones") void SetOptimizationEnabled(bool bEnabled);
	UFUNCTION(BlueprintCallable, Category="Render Zones") void RefreshVisibility();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
	UFUNCTION() void OnDoorStateChanged();
	void ShowAll();

	FTimerHandle RefreshTimer;
};