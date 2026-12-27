#pragma once

// GraphicsContext 的 OpenGL 实现：把窗口的原生 GL 上下文设为当前线程的上下文，
// 并负责加载 GL 函数指针（Glad）与提交双缓冲交换。
#include "Petalume/Renderer/GraphicsContext.h"

struct GLFWwindow;

namespace Petalume {

	// 只持有窗口句柄，不做资源管理；真正的 GL 上下文由 GLFW 在创建窗口时一并创建。
	class OpenGLContext : public GraphicsContext
	{
	public:
		OpenGLContext(GLFWwindow* windowHandle);

		// Init 必须在窗口创建之后、任何 GL 调用之前执行一次；SwapBuffers 每帧调用一次
		virtual void Init() override;
		virtual void SwapBuffers() override;
	private:
		GLFWwindow* m_WindowHandle;		// 上下文所属的原生窗口，GL 上下文与它绑定
	};

}