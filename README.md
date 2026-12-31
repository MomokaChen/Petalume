# Petalume

从零手写的轻量级 C++ 游戏引擎，用于学习游戏引擎架构的个人长期项目，目前处于早期开发阶段。

A lightweight C++ game engine built from scratch for learning engine architecture. Early-stage personal project.

## 简介

Petalume 由引擎静态库（`Petalume`）和示例客户端（`Sandbox`）组成。目前已搭建出完整的应用骨架——应用与图层、事件系统、GLFW 窗口与输入、日志、OpenGL 渲染上下文、渲染器抽象（缓冲、顶点布局、顶点数组、着色器与正交相机），以及基于 OpenGL 的 ImGui 调试界面。仅支持 Windows。

Petalume consists of an engine static library (`Petalume`) and a sandbox client (`Sandbox`). The core application skeleton is in place: application and layers, events, GLFW windowing and input, logging, an OpenGL rendering context, a renderer abstraction (buffers, vertex layouts, vertex arrays, shaders and an orthographic camera), and an ImGui debug UI on top of OpenGL. Windows only.

## 已实现功能

**应用与图层**

- `Application` 主循环：创建窗口、分发事件、逐帧更新图层并渲染 ImGui
- `Layer` / `LayerStack`：Layer 与 Overlay 两种层级，提供挂载、卸载、更新、事件与 ImGui 渲染回调
- `EntryPoint`：客户端继承 `Application` 并实现 `CreateApplication()` 即可启动

**事件系统**

- 基于类型的事件分发（`EventDispatcher`）与事件分类位过滤
- 应用事件：窗口关闭、窗口缩放、AppTick / AppUpdate / AppRender
- 键盘事件：按下、释放、输入字符
- 鼠标事件：移动、滚动、按键按下 / 释放
- 当前为阻塞式即时分发

**窗口与输入**

- 基于 GLFW 的窗口封装：VSync、原生窗口句柄、窗口事件回调
- 轮询式输入查询：键盘按键、鼠标按键、鼠标坐标
- 平台无关键码常量 `PL_KEY_*` / `PL_MOUSE_BUTTON_*`，由 `Petalume.h` 统一导出

**渲染**

- `Renderer` 场景渲染入口：`BeginScene(camera)` / `EndScene()` / `Submit(shader, vertexArray)`，统一缓存并上传相机矩阵
- `RenderCommand` 静态渲染命令层，`RendererAPI` 渲染后端接口与 `OpenGLRendererAPI` 实现（当前为 OpenGL）
- `OrthographicCamera`：正交投影，支持位置与绕 Z 轴旋转，提供投影 / 视图 / 视图投影矩阵
- `GraphicsContext` 图形上下文抽象接口，`OpenGLContext` 基于 GLFW + Glad 实现上下文初始化与缓冲交换
- 启动时输出显卡厂商、渲染器与 OpenGL 版本信息
- `VertexBuffer` / `IndexBuffer` 抽象与 OpenGL 实现（VBO / EBO）
- `VertexArray` 抽象与 OpenGL 实现（VAO）：把顶点缓冲、布局与索引缓冲打包，`AddVertexBuffer` 自动完成顶点属性配置
- 顶点缓冲布局：`ShaderDataType`、`BufferElement`、`BufferLayout` 描述顶点属性的类型、分量数、字节偏移与步长
- `Shader`：GLSL 顶点 / 片元着色器的编译、链接、绑定、uniform 上传与错误日志，支持多套着色器程序
- 测试图形：渐变三角形与蓝色正方形在正交相机下渲染，主循环通过 `Renderer::Submit` 提交（演示相机平移与旋转）

**调试与基础设施**

- ImGui 调试界面层：支持 Docking 与多视口，Sandbox 内置示例窗口
- spdlog 日志系统：核心 / 客户端双 logger（`PL_CORE_*` / `PL_*`）
- 平台相关宏与断言宏（仅 Windows）

## 技术栈

| 用途      | 依赖                                |
| ------- | --------------------------------- |
| 语言 / 构建 | C++17、Premake5、Visual Studio 2022 |
| 窗口 / 输入 | GLFW                              |
| 图形      | OpenGL（GLSL 3.30）、Glad            |
| 调试界面    | Dear ImGui                        |
| 日志      | spdlog                            |
| 数学      | glm                               |

## 项目结构

```
Petalume/
├── Petalume/                 # 引擎核心库（StaticLib）
│   ├── src/
│   │   ├── plpch.h / plpch.cpp     # 预编译头
│   │   ├── Petalume.h              # 引擎统一入口头文件
│   │   ├── Petalume/
│   │   │   ├── Application.h/cpp   # 应用基类与主循环
│   │   │   ├── Core.h              # 平台 / 导出 / 断言宏
│   │   │   ├── EntryPoint.h        # 客户端入口（main）
│   │   │   ├── Log.h/cpp           # spdlog 日志封装
│   │   │   ├── Layer.h/cpp         # 图层基类
│   │   │   ├── LayerStack.h/cpp    # 图层栈（Layer / Overlay）
│   │   │   ├── Window.h            # 窗口抽象接口
│   │   │   ├── Input.h             # 输入抽象接口
│   │   │   ├── KeyCodes.h          # 键盘键码常量
│   │   │   ├── MouseButtonCodes.h  # 鼠标键码常量
│   │   │   ├── Renderer/
│   │   │   │   ├── Renderer.h/cpp        # 场景渲染入口（BeginScene / Submit / EndScene）
│   │   │   │   ├── RenderCommand.h/cpp   # 静态渲染命令转发层
│   │   │   │   ├── RendererAPI.h/cpp     # 渲染后端抽象接口与 API 枚举
│   │   │   │   ├── OrthographicCamera.h/cpp # 正交相机与视图 / 投影矩阵
│   │   │   │   ├── Buffer.h/cpp          # 顶点 / 索引缓冲抽象、顶点布局与工厂
│   │   │   │   ├── VertexArray.h/cpp     # 顶点数组抽象与工厂
│   │   │   │   ├── Shader.h/cpp          # GLSL 着色器编译、链接与 uniform 上传
│   │   │   │   └── GraphicsContext.h     # 图形上下文抽象接口
│   │   │   ├── Events/             # 事件系统
│   │   │   │   ├── Event.h              # Event / EventDispatcher / 事件类型与分类
│   │   │   │   ├── ApplicationEvent.h   # 窗口与应用事件
│   │   │   │   ├── KeyEvent.h           # 键盘事件
│   │   │   │   └── MouseEvent.h         # 鼠标事件
│   │   │   └── ImGui/
│   │   │       ├── ImGuiLayer.h/cpp     # ImGui 调试界面图层
│   │   │       └── ImGuiBuild.cpp       # ImGui 的 OpenGL3 / GLFW 后端
│   │   └── Platform/
│   │       ├── OpenGL/
│   │       │   ├── OpenGLContext.h/cpp     # OpenGL 上下文实现
│   │       │   ├── OpenGLRendererAPI.h/cpp # 渲染命令的 OpenGL 实现
│   │       │   ├── OpenGLBuffer.h/cpp      # VBO / EBO 的 OpenGL 实现
│   │       │   └── OpenGLVertexArray.h/cpp # VAO 的 OpenGL 实现与属性配置
│   │       └── Windows/
│   │           ├── WindowsWindow.h/cpp  # GLFW 窗口实现
│   │           └── WindowsInput.h/cpp   # GLFW 输入实现
│   └── vendor/
│       ├── spdlog/           # 日志库（git submodule）
│       ├── GLFW/             # 窗口 / 输入库（git submodule）
│       ├── imgui/            # 调试 UI 库（git submodule）
│       ├── glm/              # 数学库（git submodule）
│       └── Glad/             # OpenGL 函数加载器
├── Sandbox/                  # 示例应用（ConsoleApp）
│   └── src/SandboxApp.cpp    # ExampleLayer：输入轮询 / 事件与 ImGui 窗口示例
├── premake5.lua              # Premake5 构建配置
├── GenerateProject.bat       # 生成 VS2022 工程脚本
├── LICENSE                   # Apache-2.0
├── NOTICE                    # 版权声明
└── README.md
```

## 构建

- 环境：Windows、Visual Studio 2022、自带 Premake5（`vendor/bin/premake/premake5.exe`）
- 生成工程：运行 `GenerateProject.bat`，或直接用 Visual Studio 打开已生成的 `Petalume.sln`
- 配置：Debug / Release / Dist（x64）；引擎编译为静态库，与 GLFW、Glad、ImGui 一起链接进 Sandbox
- 依赖管理：spdlog、GLFW、ImGui、glm 为 git submodule，克隆时使用 `git clone --recursive`，或执行 `git submodule update --init --recursive`

## 许可证

[Apache-2.0](LICENSE)

Copyright 2026 MomokaChen
