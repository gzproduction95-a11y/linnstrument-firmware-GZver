# linnstrument-firmware-GZver

[English](README.md)

**2.4.0-x7** 是 GZ_Beatz 维护的 LinnStrument 非官方固件，基于 Roger Linn Design 的 [2.4.0 发布源码](https://github.com/rogerlinndesign/linnstrument-firmware/tree/2.4.0)。它把 GZver 演奏功能移植到 2.4.0，并保留官方的原生调内行与单通道压力来源设置。

## 演奏功能

| 功能 | 入口和用法 |
| --- | --- |
| **3×4 Scalar Layout** | 在 LinnStrument 200 的 Global Settings 短按第 19 列最下格。横向每格 3 个半音，纵向每格 4 个半音，整体虚拟降低一个八度。跨格滑动按当前音阶逐级重触发，红灯只标记 MIDI 音高和八度完全相同的格子。 |
| **Dynamic Strum** | 开启 Split，在 **Per-Split Settings → Special → Strum** 短按，依次切换关闭、Classic、Dynamic、关闭。选中的 Split 是白色扫弦区，另一侧提供静音和弦输入。八行使用每轮扫弦开始时的和弦快照，支持持续音、重触发和 Legato。 |
| **Harpejji 模式** | 在 LinnStrument 200 的 Global Settings 短按第 20 列最下格。纵向摆放，功能键一端靠近身体，音高从左向右、从下向上升高。把 Played Touch 设为 **SAME** 可查看同音灯光。One Channel 下进入模式时 Pitch/X 临时关闭，可按 Split 手动开启。模式开启时，Switch 1/2 的分区类操作作用于两侧。 |

两种自定义布局互斥。开关启用时常亮白色，关闭时随 Tap Tempo 蓝色闪烁。正常演奏 MIDI 发送实际音高。[User Firmware Mode](user_firmware_mode.md) 会把演奏音符替换为物理行列坐标消息。

## 安装与验证

请阅读[安装和实机验收指南](INSTALLATION_zh-CN.md)。LinnStrument 200 面板显示 **240-X7**。本版已通过桌面回归和 Arduino Due 编译。演奏手感仍待实机验收，尤其是 LinnStrument 128，其面板没有两个自定义布局入口。

构建和测试结果可在 [GitHub Actions](https://github.com/gzproduction95-a11y/linnstrument-firmware-GZver/actions) 查看。旧版 [2.3.4-x7 Release](https://github.com/gzproduction95-a11y/linnstrument-firmware-GZver/releases/tag/v2.3.4-x7) 及其[对应文档](https://github.com/gzproduction95-a11y/linnstrument-firmware-GZver/tree/v2.3.4-x7)仍可访问。

本版采用 **v20** 设置格式。刷写前备份设置、校准和音序器项目，回到旧版时使用升级前的备份。Dynamic Strum 演奏中，如果要用 MIDI 关闭 Split，请先松手。切换时仍按住的格子可能被识别为一次新的普通按键。

## 构建与测试

使用 Go 1.25+、Arduino CLI 和 Arduino SAM Boards **1.6.12**。将检出目录命名为 `linnstrument-firmware`，以匹配 Arduino 草图文件名。目标板为 Arduino Due (Native USB Port)。

~~~sh
arduino-cli core install arduino:sam@1.6.12
go run ./tools/linnstrument test
go run ./tools/linnstrument build
~~~

另见[贡献文档](CONTRIBUTING.md)、[虚拟 LinnStrument](tools/virtual/README.md)、[MIDI 参考](midi.md)和[更新日志](CHANGELOG_zh-CN.md)。

## 致谢与许可证

感谢 Roger Linn 和整个 LinnStrument / Roger Linn Design 团队创造 LinnStrument，并开放固件源码供修改和实验。

3×4 Scalar Layout 的灵感来自 Mike Gao 的 Polyplayground 应用。本项目由 GZ_Beatz 独立维护，Roger Linn Design 不提供官方支持。[Apache License 2.0](LICENSE.txt)
