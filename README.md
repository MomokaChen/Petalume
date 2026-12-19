# Petalume

从零手写的轻量级 C++ 游戏引擎（个人长期项目，早期开发中）

A lightweight C++ game engine written from scratch. My own long-term project, early stage.

## 简介

Petalume 是一个自研 C++ 游戏引擎，目前处于早期开发阶段，已完成引擎基础框架：解决方案骨架、`Application` 应用基类与主循环、`EntryPoint` 入口封装、Windows 平台导出宏、基于 spdlog 的日志系统、阻塞式事件系统（应用 / 键盘 / 鼠标事件）、图层系统（`Layer` / `LayerStack`）、基于 GLFW 的窗口抽象与 Windows 实现、输入抽象与 Windows 实现（含 `PL_KEY_*` / `PL_MOUSE_BUTTON_*` 键码常量）、基于 OpenGL 3 后端的 ImGui 调试界面层、预编译头、glm 数学库接入，以及 Premake5 构建配置。本项目仅作个人学习用途，非商业性质，全部代码开放以供参考。

Petalume is a self-developed C++ game engine in early development. The engine foundation is in place: the solution skeleton, an `Application` base class with its main loop, an `EntryPoint` abstraction, Windows export macros, an spdlog-based logging system, a blocking event system (application / keyboard / mouse events), a layer system (`Layer` / `LayerStack`), a GLFW-based window abstraction with a Windows implementation, an input abstraction with a Windows implementation (including `PL_KEY_*` / `PL_MOUSE_BUTTON_*` key code constants), an ImGui debug UI layer backed by OpenGL 3, a precompiled header, glm math library integration, and a Premake5 build setup. Purely for personal learning, non‑commercial, all code open for reference.

**项目状态：开发早期（窗口 + 事件 + 图层 + 输入与键码 + ImGui 调试界面 + glm）**

## 当前进度

- [x] 解决方案骨架（`Petalume/` 引擎 DLL + `Sandbox/` 示例应用）
- [x] `Application` 应用基类与主循环：创建窗口、绑定事件回调、逐帧更新图层、处理窗口关闭事件
- [x] `EntryPoint` 入口封装 —— 客户端只需继承 `Application` 并实现 `CreateApplication()` 即可启动
- [x] 平台与导出宏（`Core.h`，当前仅支持 Windows）
- [x] 日志系统（基于 spdlog：核心 / 客户端双 logger，`PL_CORE_*` 与 `PL_*` 日志宏，入口处自动初始化）
- [x] 事件系统：`Event` 基类与 `EventDispatcher` 分发器、事件类型 / 分类位标记、`EVENT_CLASS_TYPE` / `EVENT_CLASS_CATEGORY` 宏；应用事件（窗口关闭 / 缩放、AppTick / AppUpdate / AppRender）、键盘事件（按下 / 释放 / 输入字符）、鼠标事件（移动 / 滚动 / 按钮按下 / 释放）；当前为阻塞式立即分发
- [x] 图层系统：`Layer` 生命周期接口（`OnAttach` / `OnDetach` / `OnUpdate` / `OnEvent`），`LayerStack` 支持 Layer 与 Overlay 的压入 / 弹出及遍历
- [x] 窗口抽象与 Windows 实现：`Window` / `WindowsWindow`，基于 GLFW 完成初始化、窗口创建、VSync 开关、原生窗口句柄获取、事件回调转发，并创建 OpenGL 上下文、通过 Glad 加载 GL 函数
- [x] 输入抽象与 Windows 实现：`Input` / `WindowsInput`，支持按键、鼠标按键、鼠标坐标查询；Sandbox 中同时演示了轮询（`Input::IsKeyPressed`）与事件（`KeyPressedEvent`）两种输入方式
- [x] 平台无关键码常量：`KeyCodes.h`（`PL_KEY_*`）与 `MouseButtonCodes.h`（`PL_MOUSE_BUTTON_*`），由 `Petalume.h` 统一导出
- [x] ImGui 调试界面层：`ImGuiLayer` 创建上下文并初始化 OpenGL 3 后端，逐帧渲染、转发键鼠事件、在窗口缩放时更新视口；Sandbox 中作为 Overlay 挂载
- [x] glm 数学库接入：以 git submodule 引入，并加入引擎与 Sandbox 的 include 路径
- [x] 预编译头 `plpch.h`（常用标准库头文件 + Windows.h），已在 Premake5 中启用
- [x] Premake5 构建配置（x64，Debug / Release / Dist 三种配置；接入 GLFW、Glad、ImGui、spdlog、glm；引擎构建为 DLL 后自动拷贝到 Sandbox 输出目录）

## 项目结构

```
Petalume/
├── Petalume/                 # 引擎核心库（SharedLib / DLL）
│   ├── src/
│   │   ├── plpch.h / plpch.cpp     # 预编译头（标准库 + Windows.h）
│   │   ├── Petalume.h        # 引擎统一入口头文件
│   │   ├── Petalume/
│   │   │   ├── Application.h/cpp   # 应用基类、主循环与事件分发
│   │   │   ├── Core.h              # 平台宏 / 导出宏 / BIT 宏 / 断言宏
│   │   │   ├── EntryPoint.h        # 客户端入口（main）
│   │   │   ├── Log.h/cpp           # 日志系统（spdlog 封装）
│   │   │   ├── Layer.h/cpp         # 图层基类
│   │   │   ├── LayerStack.h/cpp    # 图层栈（Layer / Overlay）
│   │   │   ├── Window.h            # 窗口抽象接口
│   │   │   ├── Input.h             # 输入抽象接口
│   │   │   ├── KeyCodes.h          # 平台无关键码常量（PL_KEY_*）
│   │   │   ├── MouseButtonCodes.h  # 平台无关鼠标键常量（PL_MOUSE_BUTTON_*）
│   │   │   ├── Events/             # 事件系统
│   │   │   │   ├── Event.h              # Event 基类 / EventDispatcher / 事件类型与分类
│   │   │   │   ├── ApplicationEvent.h   # 窗口与应用事件
│   │   │   │   ├── KeyEvent.h           # 键盘事件
│   │   │   │   └── MouseEvent.h         # 鼠标事件
│   │   │   └── ImGui/
│   │   │       └── ImGuiLayer.h/cpp     # ImGui 调试界面图层
│   │   └── Platform/
│   │       ├── Windows/
│   │       │   ├── WindowsWindow.h/cpp  # GLFW 窗口实现
│   │       │   └── WindowsInput.h/cpp   # GLFW 输入实现
│   │       └── OpenGL/
│   │           └── ImGuiOpenGLRenderer.h/cpp  # ImGui OpenGL3 渲染后端
│   └── vendor/
│       ├── spdlog/           # 日志库（git submodule）
│       ├── GLFW/             # 窗口/输入库（git submodule）
│       ├── imgui/            # 调试 UI 库（git submodule）
│       ├── glm/              # 数学库（git submodule）
│       └── Glad/             # OpenGL 函数加载器
├── Sandbox/                  # 示例应用（ConsoleApp）
│   └── src/SandboxApp.cpp    # ExampleLayer（输入轮询 / 事件演示）+ ImGuiLayer
├── premake5.lua              # Premake5 构建配置
├── GenerateProject.bat       # 生成 VS2022 工程脚本
├── LICENSE                   # GPL-3.0
└── README.md
```

## 构建

仓库使用 Premake5 管理构建（`premake5.lua`），提供 Debug / Release / Dist 三种 x64 配置：引擎 `Petalume` 编译为 DLL，构建后会自动拷贝到 `Sandbox` 的输出目录；引擎工程已启用预编译头 `plpch.h`，引擎与 Sandbox 使用相同的动态运行时库配置。

- 生成 Visual Studio 2022 工程：运行 `GenerateProject.bat`（脚本调用仓库内自带的 `vendor/bin/premake/premake5.exe vs2022`）。
- 也可以直接用 Visual Studio 打开仓库内已生成的 `Petalume.sln` 构建。
- spdlog、GLFW、ImGui、glm 以 git submodule 形式引入，克隆仓库时请使用 `git clone --recursive`，或在已有仓库中执行 `git submodule update --init --recursive`。

## 许可证

[GPL-3.0](LICENSE)
