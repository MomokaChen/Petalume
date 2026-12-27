#pragma once

// Windows 平台窗口的具体实现：用 GLFW 创建原生窗口，并把原生输入事件翻译成引擎事件。
// 外部只通过 Window 接口使用，由 Window::Create 按平台选择实例化。

#include "Petalume/Window.h"
#include "Petalume/Renderer/GraphicsContext.h"

#include <GLFW/glfw3.h>

namespace Petalume {

	// Window 接口的 GLFW 实现：负责窗口生命周期、VSync 设置，以及把 GLFW 回调桥接成引擎事件。
	class WindowsWindow : public Window
	{
	public:
		WindowsWindow(const WindowProps& props);
		virtual ~WindowsWindow();

		// 每帧调用：先轮询原生事件（触发回调），再交换前后缓冲把这一帧呈现到屏幕
		void OnUpdate() override;

		inline unsigned int GetWidth() const override { return m_Data.Width; }
		inline unsigned int GetHeight() const override { return m_Data.Height; }

		// Window attributes
		// 注入事件回调：窗口回调触发时用它把事件继续派发给 Application/Layer 栈
		inline void SetEventCallback(const EventCallbackFn& callback) override { m_Data.EventCallback = callback; }
		void SetVSync(bool enabled) override;
		bool IsVSync() const override;

		// 返回 GLFWwindow*（void* 形式），供输入轮询和 ImGui 后端等平台代码取用
		inline virtual void* GetNativeWindow() const{ return m_Window; }
	private:
		// 构造时按顺序完成：初始化 GLFW -> 建窗口 -> 建上下文 -> 挂用户指针与回调
		virtual void Init(const WindowProps& props);
		virtual void Shutdown();
	private:
		GLFWwindow* m_Window;			// 原生 GLFW 窗口句柄，上下文与回调都挂在它上面
		GraphicsContext* m_Context;		// 图形上下文（当前为 OpenGL），负责 Init 与 SwapBuffers

		// 需要让 GLFW 回调访问的状态集合；整体作为用户指针挂到原生窗口上
		struct WindowData
		{
			std::string Title;			// 窗口标题，创建时传给 GLFW
			unsigned int Width, Height;	// 窗口客户区尺寸（像素），随 resize 回调更新
			bool VSync;					// 垂直同步状态缓存，避免反复查询驱动

			EventCallbackFn EventCallback;	// 由 Application 注入，所有原生事件都从这里转发出去
		};

		WindowData m_Data;
	};

}