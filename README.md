# Reforge

一个用 Unreal Engine 5.8 和 C++ 制作的末日生存游戏原型，围绕**生存资源、物品交互与多人属性同步**展开。

如果角色伸手就能拿到侧面的水瓶，视线正前方却还有一件稍远的物品，应该优先显示哪件？Reforge 先用碰撞扫描找出可交互物，再按距离和朝向排序。下图用两个候选点展示选择何时会反转。

![交互评分。侧前方 60 度、相距 40 厘米的物品，与正前方约 73.3 厘米的物品同分。](Docs/interaction.svg)

[设计推演](Docs/balance.md)　[61 项原生属性表](Docs/attribute-defaults.csv)　[交互组件](Source/Reforge/Private/Comps/Comp_Interaction.cpp)　[UE 自动化测试](Source/Reforge/Private/Tests/ReforgePrototypeTests.cpp)

## 这个版本有什么

这是可编译的**源码版**。工程使用 UE 自带的空白入口地图，打开后没有原版游戏场景。可以查看原生类、派生蓝图或运行下方的数值与组件测试。完整关卡、角色动作、界面蓝图、音效和第三方素材均未收录。

| 模块 | 已有逻辑 | 源码入口 |
| --- | --- | --- |
| 角色生存 | 24 项属性。生命、体力和负重有上限，饱腹、水分和卫生限制在 0 至 1。 | [AS_Character.cpp](Source/Reforge/Private/GAS/AS_Character.cpp) |
| NPC | 21 项属性，含感知范围、基础伤害、暴击和士气。 | [AS_NPC.cpp](Source/Reforge/Private/GAS/AS_NPC.cpp) |
| 载具 | 16 项属性，含油量、载重、扭矩、轮胎和引擎耐久。 | [AS_Vehicle.cpp](Source/Reforge/Private/GAS/AS_Vehicle.cpp) |
| 背包 | 按物品 ID 堆叠，支持增减、类型查询、快捷栏和库存复制通知。 | [Comp_Inventory.cpp](Source/Reforge/Private/Comps/Comp_Inventory.cpp) |
| 交互 | 定时球扫，对候选物评分，通知选中、交互和结束。 | [Comp_Interaction.cpp](Source/Reforge/Private/Comps/Comp_Interaction.cpp) |
| 网络与技能 | 玩家状态持有 GAS 能力组件，服务端接管角色与客户端收到玩家状态时分别绑定。 | [玩家状态](Source/Reforge/Private/Cores/ReforgePlayerStateBase.cpp)、[角色基类](Source/Reforge/Private/Cores/ReforgeCharacterBase.cpp) |

属性表记录 C++ 构造函数中的默认值。具体的补给效果、环境消耗、载具运动和 UI 仍需项目自己的蓝图或数据。背包 RPC 是原型代码，接入线上服务前应增加服务端物品白名单、权限和数量校验。

## 不装 UE 也可以复算

在仓库根目录运行 Python 3.9 或更高版本即可，无需安装第三方包。

```shell
python Tools/balance.py --check
python Tools/test_balance.py
```

第一条命令读取三个属性集和交互评分参数，检查 CSV 是否和源码一致，并输出交互排序和暴击期望示例。第二条命令运行数值回归测试。调整源码默认值后，可以通过 `python Tools/balance.py --write` 和 `python Tools/score_plot.py` 更新属性表和图。示例的假设与计算过程见[数值设计说明](Docs/balance.md)。

## 编译与测试

验证环境为 Windows 11、Unreal Engine 5.8.0、Visual Studio 2022 的 C++ 游戏开发工具链和 Windows SDK。请先安装 UE 与对应编译工具。项目描述文件启用了引擎内置的 Gameplay Abilities 插件。

在仓库根目录打开 PowerShell，将第一行改成本机的引擎目录。

```powershell
$UE = 'C:\Program Files\Epic Games\UE_5.8\Engine'
$Project = (Resolve-Path -LiteralPath '.\Reforge.uproject').Path
& "$UE\Build\BatchFiles\Build.bat" ReforgeEditor Win64 Development "-Project=$Project" -WaitMutex
```

编译成功后，双击 `Reforge.uproject` 查看 C++ 类。也可以直接运行无画面测试。

```powershell
& "$UE\Binaries\Win64\UnrealEditor-Cmd.exe" $Project /Engine/Maps/Entry -unattended -nopause -NullRHI -nosound -nosplash -NoLiveCoding -NoP4 -NoCrashDialog "-ExecCmds=Automation RunTests Reforge." "-TestExit=Automation Test Queue Empty"
```

| 测试 | 检查内容 |
| --- | --- |
| `Reforge.Survival.Bounds` | 角色出生状态、体温区间、生命上限及生存属性越界 |
| `Reforge.Survival.NpcAndVehicle` | NPC 暴击概率、感知范围及车辆燃油、载重 |
| `Reforge.Inventory.Stacks` | 查空、重复拾取、部分消耗、整组移除与快捷栏 |

在编辑器的自动化测试窗口搜索 `Reforge.` 也能找到这三项。它们覆盖原生组件，不验证完整关卡和多人联机流程。

## 发行说明

- 保留游戏模块和原生类。独立配置使用引擎入口地图和原生 GameMode、GameInstance，保留自定义碰撞通道和输入配置。
- 补齐结构体默认值，按组件构造期的方式设置背包复制。移除最后一个物品后直接返回零，快捷栏写入前检查有效索引。
- 原调试界面是可选依赖。没有对应蓝图时，调试命令会直接返回。
- 项目不包含引擎源码、第三方素材、编辑器历史、版本管理配置、用户存档或构建产物。

## 许可

仓库内的原创代码、示例和说明采用 [MIT 许可](LICENSE)。Unreal Engine 及其内置插件由各自的授权条款约束，需要自行安装。
