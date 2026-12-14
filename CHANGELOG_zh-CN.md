# 更新日志

## 2.4.0-x7

- 将 Scalar Layout、Dynamic Strum、Harpejji 和 MIDI Clock 恢复移植至官方 2.4.0 build 077。
- 自定义布局与官方调内行分别使用各自的弯音处理。
- 引入 v20 设置格式，可迁移官方 2.4.0 和旧 GZver 的设置。
- 覆盖 MIDI 关闭 Split 时的扫弦清理，以及 User Firmware Mode 放键事件。

## 2.3.4-x7

基于 LinnStrument OS 2.3.4。

- 加入 Harpejji 模式，并修正纵向摆放时从左向右、从下向上的音高方向。
- Split 设置预览期间保持 Harpejji 音高布局。
- Harpejji 模式下，Switch 1/2 对作用于 Split 的操作可覆盖两个 Split。
- 更新中英文发布文档。

## 2.3.4-x6

- 加入可选 3×4 Scalar Layout：横向每格 ±3 半音、纵向每格 ±4 半音。
- 加入按音阶级进的 Scalar Swipe、精确 MIDI 音高触发灯光和一八度虚拟音域。
- 加入左右对称的 per-split Dynamic Strum。
- 加入保留转位、音符顺序和开放排列的八行音高映射。
- 加入 Dynamic Sustain、每轮和弦快照、Retrigger 与原有 Legato 衔接。

## 2.3.4-x5

- 基于 LinnStrument OS 2.3.4 的 Scalar Layout 初始实机测试版本。
- 加入原子式触发音灯光刷新、精确 MIDI 音高红色覆盖和一八度虚拟音域。

早期 S01、S02、x3 和 x4 是内部开发版本，不属于公开发布。
build/device/output/linnstrument-firmware.ino.bin
Codex
codex@local
