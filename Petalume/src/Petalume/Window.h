#pragma once

// 窗口抽象：定义与平台无关的窗口接口，具体实现（GLFW 等）放在 Platform 目录下。
// 通过抽象基类 + 静态 Create 工厂，上层代码不需要包含任何平台头文件。

#include "plpch.h"

#include "Petalume/Core.h"
#include "Petalume/Events/Event.h"

namespace Petalume {

	// 窗口创建参数：默认标题与 1280x720 尺寸，放在结构体里方便以后增加参数而不破坏调用点
	struct WindowProps
	{
		std::string Title;
		unsigned int Width;
		unsigned int Height;

		WindowProps(const std::string& title = "Petalume Engine",
			unsigned int width = 1280,
			unsigned int height = 720)
			: Title(title), Width(width), Height(height)
		{
		}
	};

	// Interface representing a desktop system based Window
	// 抽象窗口接口：所有方法纯虚，平台实现只在这里被 Window::Create 选择一次
	class PETALUME_API Window
	{
	public:
		// 窗口把原生事件转换成引擎事件后，通过这个回调交还给 Application
		using EventCallbackFn = std::function<void(Event&)>;

		virtual ~Window() {}

		// 每帧末尾调用：轮询事件并交换缓冲
		virtual void OnUpdate() = 0;

		virtual unsigned int GetWidth() const = 0;
		virtual unsigned int GetHeight() const = 0;

		// Window attributes
		virtual void SetEventCallback(const EventCallbackFn& callback) = 0;
		virtual void SetVSync(bool enabled) = 0;
		virtual bool IsVSync() const = 0;

		// 返回底层窗口句柄（如 GLFWwindow*），供 ImGui 等第三方库对接
		virtual void* GetNativeWindow() const = 0;

		// 工厂方法：在平台实现文件里定义，根据当前平台返回对应的 Window 子类实例
		static Window* Create(const WindowProps& props = WindowProps());
	};

}