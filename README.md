# 東方海恵堂　～ Marine Benefit.

**简体中文** · [English](README.en.md)

《东方海惠堂》日文原版的反编译项目。

游戏主体已用 C++ 还原，重新构建的 `th_kaikeidou.exe` 与日文原版逐字节一致。

跨平台支持、录像回放和练习器等功能见增强版 [thkkd-plus](https://github.com/Renko2333/thkkd-plus)。

## 主工程完成度

| 项目 | 结果 |
|---|---:|
| 游戏函数还原 | ![](docs/progress.svg) **100%** |
| 可执行文件匹配 | ![](docs/progress.svg) **100%** |
| 已还原的游戏函数 | 639 / 639 |
| 匹配的指令字节 | 855,843 / 855,843 |
| 游戏主体剩余汇编代码 | 0 字节 |
| 匹配的文件字节 | 3,208,192 / 3,208,192 |
| 差异字节 | 0 |
| 可复现构建 | 已验证 |

指令字节统计包括 639 个游戏函数和 3 个由 VC++ 生成的数学辅助函数。

## 目标程序

日文原版 `th_kaikeidou.exe`（2013 年 8 月 5 日，Windows x86）

**SHA-256**

```text
14547c3d93c24b90563c241dc257b3b17021fd6e3d8f48e4ab009a7b9154fd61
```

## 构建

已在 Windows 11 x64 上使用 [Python 3.14（64 位）](https://www.python.org/downloads/windows/) 和系统自带的 `tar.exe` 验证构建。

在仓库根目录打开 PowerShell，执行以下命令。

```powershell
python -B proj/build.py first
```

首次构建时，脚本会从微软和 DX Library 官网下载约 799 MB 的文件，校验 SHA-256 后自动准备构建依赖。无需安装 Visual Studio，也无需原版游戏。

最终生成的 `build/first/Release/th_kaikeidou.exe` 与日文原版逐字节一致。脚本会自动核对文件大小和 SHA-256。

Visual Studio 工程、构建产物及源码改动的验证方法见[构建指南](BUILD.md)。

## 历史版本

- [versions/2013-06-03/](versions/2013-06-03/)
- [versions/2012-05-09/](versions/2012-05-09/)

## 运行游戏

运行游戏时需自行提供同版本的 `dat.dxa` 和 `bgm.dxa`。

## 许可

本项目为非官方反编译项目。MIT 许可证仅适用于本项目的自有源码及构建脚本。

《东方海惠堂》由原色空間制作，是东方 Project 的二次创作。原版程序、游戏数据、图像、音乐、音效及文本等内容的著作权归各自的权利人所有。东方 Project 相关权利归上海爱丽丝幻乐团（ZUN）所有。
