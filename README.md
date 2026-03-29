# DPAUXAnalyzer V2 LLA

## 中文说明

### 简介

本仓库是原始仓库 [Alex-the-Smart/DPAUXAnalyzer](https://github.com/Alex-the-Smart/DPAUXAnalyzer?tab=readme-ov-file) 的 V2 移植版，目标是将原有 Saleae DisplayPort AUX 低级分析器迁移到 FrameV2，使其可以直接作为 Logic 2 高级分析器的底层输入。

该插件用于 Saleae Logic 2 协议分析。

它与原始 V1 版本的区别在于：

- 工程与仓库名称显式带有 `V2`
- 输出支持 Saleae Logic 2 的 `FrameV2`
- 可直接配合事务级 HLA 使用
- Windows 编译产物为 `DisplayPortAUXAnalyzerV2.dll`

配套的高级分析器仓库：

- [cnbright/DPAUXAnalyzerHLA](https://github.com/cnbright/DPAUXAnalyzerHLA)

建议将本仓库生成的 LLA 与上面的 HLA 配合使用，以获得事务级 DisplayPort AUX 解析结果。

### 仓库内容

- `source/`
  - C++ 低级分析器源码
- `AnalyzerSDK/`
  - 打包在仓库内的 Saleae Analyzer SDK
- `Visual Studio/`
  - Visual Studio 2022 工程
- `CMakeLists.txt`
  - CMake 构建入口
- `build_analyzer.py`
  - Linux/macOS 下的脚本构建入口
- `compiled/x64/DisplayPortAUXAnalyzerV2.dll`
  - 已编译的 Windows x64 产物

### FrameV2 输出格式

- `sync`
  - `sync_count`
  - `detected_bitrate`
- `start`
  - `packet_index`
- `data`
  - `packet_index`
  - `byte_index`
  - `byte_value`
- `stop`
  - `packet_index`

### 编译方法

#### Windows / Visual Studio 2022

前提：

- Visual Studio 2022 或 Visual Studio Build Tools 2022
- 已安装 Windows 10 SDK `10.0.19041.0` 或兼容版本
- 已安装 MSVC `v143` 工具集

编译步骤：

1. 打开：
   - `Visual Studio/DisplayPortAUXAnalyzerV2.sln`
2. 选择配置：
   - `Release | x64`
3. 执行生成：
   - Build Solution
4. 输出文件位于：
   - `Visual Studio/x64/Release/DisplayPortAUXAnalyzerV2.dll`

命令行编译示例：

```powershell
"C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" `
  "Visual Studio\DisplayPortAUXAnalyzerV2.sln" `
  /t:Build /p:Configuration=Release /p:Platform=x64 /m
```

#### CMake

前提：

- 64 位 CMake
- 可用的 C++ 编译器

示例：

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
```

#### Linux / macOS 脚本方式

前提：

- Python 3
- g++

示例：

```bash
python3 build_analyzer.py
```

说明：

- `build_analyzer.py` 会根据架构选择 `AnalyzerSDK/lib_x86_64` 或 `AnalyzerSDK/lib_arm64`
- 该脚本适合快速本地构建；推荐优先使用 CMake

### 使用说明

在 Logic 2 中导入生成的 `DisplayPortAUXAnalyzerV2.dll` 后，分析器显示名称为：

- `Display Port AUX V2`

最低支持版本：

- `Logic 2.3.43`

## English

### Overview

This repository is the V2 port of the original project [Alex-the-Smart/DPAUXAnalyzer](https://github.com/Alex-the-Smart/DPAUXAnalyzer?tab=readme-ov-file). Its purpose is to migrate the original Saleae DisplayPort AUX low-level analyzer to FrameV2 so it can be used directly as the input for Logic 2 High-Level Analyzers.

This plugin is intended for Saleae Logic 2 protocol analysis.

Compared with the original V1 repository:

- The repository and project names explicitly include `V2`
- The analyzer emits Saleae Logic 2 `FrameV2`
- It is intended to work directly with transaction-level HLAs
- The Windows build artifact is `DisplayPortAUXAnalyzerV2.dll`

Companion HLA repository:

- [cnbright/DPAUXAnalyzerHLA](https://github.com/cnbright/DPAUXAnalyzerHLA)

It is recommended to use the LLA from this repository together with the HLA above for transaction-level DisplayPort AUX decoding.

### Repository Contents

- `source/`
  - C++ low-level analyzer source
- `AnalyzerSDK/`
  - Bundled Saleae Analyzer SDK
- `Visual Studio/`
  - Visual Studio 2022 project files
- `CMakeLists.txt`
  - CMake build entry point
- `build_analyzer.py`
  - Script-based build entry point for Linux/macOS
- `compiled/x64/DisplayPortAUXAnalyzerV2.dll`
  - Prebuilt Windows x64 binary

### FrameV2 Output Format

- `sync`
  - `sync_count`
  - `detected_bitrate`
- `start`
  - `packet_index`
- `data`
  - `packet_index`
  - `byte_index`
  - `byte_value`
- `stop`
  - `packet_index`

### Build Instructions

#### Windows / Visual Studio 2022

Requirements:

- Visual Studio 2022 or Visual Studio Build Tools 2022
- Windows 10 SDK `10.0.19041.0` or a compatible installed version
- MSVC `v143` toolset

Build steps:

1. Open:
   - `Visual Studio/DisplayPortAUXAnalyzerV2.sln`
2. Select:
   - `Release | x64`
3. Build the solution
4. Output binary:
   - `Visual Studio/x64/Release/DisplayPortAUXAnalyzerV2.dll`

Command-line example:

```powershell
"C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" `
  "Visual Studio\DisplayPortAUXAnalyzerV2.sln" `
  /t:Build /p:Configuration=Release /p:Platform=x64 /m
```

#### CMake

Requirements:

- 64-bit CMake
- A working C++ compiler

Example:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
```

#### Linux / macOS Script Build

Requirements:

- Python 3
- g++

Example:

```bash
python3 build_analyzer.py
```

Notes:

- `build_analyzer.py` selects `AnalyzerSDK/lib_x86_64` or `AnalyzerSDK/lib_arm64` based on the active architecture
- The script is useful for quick local builds; CMake is preferred

### Usage

After loading `DisplayPortAUXAnalyzerV2.dll` into Logic 2, the analyzer display name is:

- `Display Port AUX V2`

Minimum supported version:

- `Logic 2.3.43`
