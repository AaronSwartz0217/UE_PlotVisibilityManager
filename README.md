# UE_PlotVisibilityManager · NIBS 区域剔除与房间可见性（F-03）

NIBS 的运行时可见性工具，仓库内插件名为 `RoomVisibilityKit`，已适配 **UE 5.4.4 源码版**。以 TriggerBox 为房间边界，玩家进入时显示房间内家具、灯光与特效，离开时隐藏；可选门控渲染与地块（A/B）切换。

只切换隐藏状态、灯光组件可见性、粒子激活状态与可选 Tick，不改碰撞、导航、Actor 变换，不写资产与日志。

## 类一览

| 类 | 作用 | 是否必需 |
|---|---|---|
| `ACC_RoomVisibilityController` | 单房间剔除：TriggerBox 进出判定，开关 `InteriorActors` / `RoomLights` / `RoomEffects` | 必需 |
| `ACC_DoorVisibilityManager` | 门控渲染：同一时间只显示玩家所在房间；门开时显示相邻房间与外部细节 | 可选 |
| `ACC_InteractiveDoubleDoor` | 双开门基类，供门控管理器获取开关状态 | 可选 |
| `ACC_PlotVisibilityManager` | 地块（A/B）切换：整组房间、地块散件与可选流送关卡 | 可选 |

## 安装

1. 把仓库内 `RoomVisibilityKit` 目录（含 `RoomVisibilityKit.uplugin` 与 `Source/`）放到项目 `Plugins/RoomVisibilityKit`。
2. 在 `.uproject` 中启用 `RoomVisibilityKit`；插件默认同时启用 `Niagara`。
3. 用 UE 5.4.4 源码版重新生成工程并编译。

## 单房间剔除

1. 新建蓝图，父类选 `CC_RoomVisibilityController`（如 `BP_RoomVisibility`）。
2. 调整根组件 `TriggerBox` 的 Extent 覆盖房间范围。
3. 任选一种收集方式：
   - 手动填写 `InteriorActors`、`RoomLights`、`RoomEffects`；
   - 勾选 `bUseBoxSelection`，在细节面板点 `CollectActorsInsideBox`，自动收集框内目标（会跳过已被其他控制器占用的 Actor）。
4. 选项：
   - `bManageInteriorActorTick`：仅对可安全停 Tick 的装饰 Actor 开启；
   - `bAutomaticPlayerDetection`：默认开启，按 0.25 s 轮询 Player0 是否在框内；被门控管理器接管时关闭。
5. 蓝图可调用 `SetRoomActive(bool)` 强制开关房间。

## 门控渲染（可选）

1. 新建蓝图，父类选 `CC_DoorVisibilityManager`。
2. 在 `Rooms` 中逐项配置：`RoomId`、`Door`、`Visibility`（对应房间控制器）、`Center` 与 `HalfExtent`（用于判断玩家所在房间）。
3. 设置 `ExteriorDetails`（走廊、外部细节）与 `bOptimizationEnabled`；可用 `SetOptimizationEnabled` / `RefreshVisibility` 控制。
4. 默认每 0.1 s 刷新一次：只显示玩家所在房间；门开着时同时显示门两侧；不在任何房间时显示外部细节。

门类可用仓库自带的 `CC_InteractiveDoubleDoor`：

- 左右门扇组件名默认 `2_017` / `2_018`，开角 `90` / `-90`，开门时长 `0.8 s`，交互距离 `350`；
- 事件 `OnDoorOpening` / `OnDoorClosed`；
- 工程已有门系统时，可删除该类，把 `FCC_DoorVisibilityZone::Door` 换成自己的门类。

## 地块切换（可选）

1. 新建蓝图，父类选 `CC_PlotVisibilityManager`。
2. 在 `Plots` 中配置 `PlotId`、`Rooms`、`PlotActors`，需要时填 `LevelName` 做流送关卡切换。
3. `StartPlotId` 默认 `A`，`bApplyOnBeginPlay` 默认开局应用，`bUnloadPreviousLevel` 控制切换后是否卸载上一地块的流送关卡。
4. 直接调用 `SetActivePlot(FName)` 切换；传送系统接入后可改调 `OnTeleportArrived(From, To)`，由 `CanEnterPlot` 决定是否放行，默认放行。

## 行为边界

| 会改 | 不会改 |
|---|---|
| Actor 隐藏状态 | 碰撞 |
| 灯光组件可见性 | 导航 |
| Niagara/Cascade 特效激活 | Actor 变换 |
| 可选装饰 Actor Tick | 资产与日志 |

## 已知限制

- 单机逻辑，只检查 Player0。
- 房间自动检测依赖 TriggerBox 轮询（0.25 s），快速穿越边界可能有一帧级延迟。
- 门控管理器与房间自动检测不要同时开启；由门控接管时需关闭房间的 `bAutomaticPlayerDetection`。
- `OnTeleportArrived` 当前为占位入口，传送系统尚未接入。
- 地块流送只按 `LevelName` 做加载/卸载，不负责传送、存档与网络同步。

## 目录

```
RoomVisibilityKit.uplugin
Source/RoomVisibilityKit/
  RoomVisibilityKit.Build.cs
  Public/CC_RoomVisibilityController.h
  Public/CC_DoorVisibilityManager.h
  Public/CC_InteractiveDoubleDoor.h
  Public/CC_PlotVisibilityManager.h
  Private/*.cpp
```
