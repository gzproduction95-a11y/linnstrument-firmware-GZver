# 2.4.0-x7 安装与实机验收

[English](INSTALLATION.md)

1. 备份升级前的设置、校准和音序器项目，并保留当前固件。2.4.0-x7 保存的 v20 设置在回退时需要使用升级前的备份。
2. 按 [README](README_zh-CN.md#构建与测试) 构建，或使用本仓库对应 2.4.0-x7 源码且已经验证的固件构建产物。如果下载的是压缩包，先解压得到 BIN。
3. 准备一个专用文件夹，只放本次要刷的 BIN 和官方 LinnStrument Updater。macOS 上用 Finder 把解压后的 Updater 拖进这个目录。
4. 用 USB 直连设备，进入 Global Settings，短按 **OS Update**，再启动 Updater。核对它显示的固件文件名后再开始，刷写期间保持供电和 USB 连接。
5. 在 LinnStrument 200 的 **OS Version** 确认显示 `240-X7`。先试普通音符和压力，再开启自定义模式。

## 实机检查

- 关闭两个自定义布局，测试原生调内行及其滑音。
- 检查布局入口、Scalar Swipe、同音同八度红灯，以及 Harpejji 音高方向、Split 预览、Pitch/X 和 Switch 1/2。
- 左右各试一次 Dynamic Strum。在扫弦中和每轮之间换和弦，松手并切换模式，通过 MIDI 监视器检查意外音符。
- 自动熄灯后唤醒，检查 Tap Tempo 和两个布局开关是否闪烁。再测外部 MIDI Clock 停发后的恢复。
- 断电重启，检查校准、预设和 Projects 是否保留。

如果设备表现异常，通过 OS Update 回退到已知正常的固件。若面板无响应，只按住 Global Settings 再接入 USB，进入 FWUP 恢复。详见 [Roger Linn Design 官方更新流程](https://www.rogerlinndesign.com/support/support-linnstrument-update-software)。
