# Splendor Mobile Prototype

这是一个 Unreal Engine 5.8 C++ 雏形项目，目标是横屏安卓设备。它直接使用 Canvas 绘制桌游界面，因此不依赖蓝图 Widget 或美术资源，打开后即可看到完整的可交互回合。

## 已实现

- 五种普通宝石和黄金万能宝石，包含银行、玩家和对手持有量。
- 合法拿取规则：三个不同颜色，或银行至少有四枚时拿两个相同颜色。
- 三级发展卡、永久宝石折扣、分数、黄金补差购买。
- 预留发展卡、最多三张，以及预留时取得黄金。
- 自动访问贵族、15 分胜利、重新开始。
- 一个简单的自动对手：优先购买能支付的高分卡，否则拿取三种宝石。
- Windows 鼠标测试与 Android 触屏输入；画面锁定横屏。

## 在编辑器中运行

1. 安装 Unreal Engine 5.8 和 Visual Studio 2022 的 C++ 游戏开发工作负载。若使用其它 UE5 小版本，先右键 `SplendorMobile.uproject`，选择对应版本的引擎。
2. 双击 `SplendorMobile.uproject`。首次打开时 Unreal 会生成项目文件并编译模块。
3. 点击编辑器的 Play。无需创建关卡，项目使用引擎自带的 Entry 地图并在其上绘制棋盘。

测试操作：点宝石选择；点 `TAKE` 执行拿取；点市场发展卡主体或 `BUY` 购买；点卡片最下方的 `RESERVE` 预留；底部预留卡可直接购买。

## 打包 Android APK

1. 在 Unreal 的 `Platforms > Android` 中确认 SDK、NDK、JDK 状态均为有效。UE 5.8 使用 Android Studio 的 SDK 配置；如果项目所用 UE 版本不支持 API 35，请在 Project Settings 中把 `Target SDK Version` 调整为该版本支持的最新 API。
2. 将 Android 设备切到开发者模式并启用 USB 调试，或只生成 APK 后自行传输安装。
3. 编辑器菜单选择 `Platforms > Android > Package Project > Android (ASTC)`，Development 配置会在项目的 `Saved/StagedBuilds/Android_ASTC` 或所选归档目录生成 APK。

也可用 Unreal Automation Tool：

```powershell
RunUAT.bat BuildCookRun -project="E:\Program_Projects_Storage\others\Splendor\SplendorMobile.uproject" -noP4 -platform=Android -clientconfig=Development -cook -build -stage -package -pak -archive -archivedirectory="E:\Program_Projects_Storage\others\Splendor\Build\Android"
```

## 后续建议

目前是一个单机对战雏形。下一阶段适合将 Canvas UI 升级为 UMG 卡牌、添加完整的每级四张市场牌、弃宝石流程、多人网络同步、存档、音效和正式美术资源。
