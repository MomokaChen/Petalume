// OpenGLContext 的实现：绑定当前上下文、初始化 Glad 并打印 OpenGL 基本信息。
// 调用顺序是硬约束：makeContextCurrent 必须早于 gladLoadGLLoader，否则函数指针取不到位。
#include "plpch.h"
#include "OpenGLContext.h"

#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <GL/GL.h>

namespace Petalume {

	OpenGLContext::OpenGLContext(GLFWwindow* windowHandle)
		: m_WindowHandle(windowHandle)
	{
		// 句柄为空说明窗口创建失败，之后任何 GL 调用都无意义，因此在构造期就断言拦截
		PL_CORE_ASSERT(windowHandle, "Window handle is null!")
	}

	void OpenGLContext::Init()
	{
		// 1. 先让该窗口的 GL 上下文成为当前线程的上下文，
		//    否则 Glad 通过 glfwGetProcAddress 查不到有效的函数地址。
		glfwMakeContextCurrent(m_WindowHandle);
		// 2. Glad 在运行时加载 GL 函数指针（Windows 上无法直接链接到新版 OpenGL API）
		int status = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
		PL_CORE_ASSERT(status, "Failed to initialize Glad!");

		// 打印驱动信息，便于排查"驱动版本过低 / 落到了软件渲染"这类环境问题
		PL_CORE_INFO("OpenGL Info:");
		PL_CORE_INFO("  Vendor: {0}", (const char*)glGetString(GL_VENDOR));
		PL_CORE_INFO("  Renderer: {0}", (const char*)glGetString(GL_RENDERER));
		PL_CORE_INFO("  Version: {0}", (const char*)glGetString(GL_VERSION));
	}

	void OpenGLContext::SwapBuffers()
	{
		// 双缓冲交换：把后台缓冲绘制的内容呈现到窗口，是否阻塞等垂直同步由 VSync 决定
		glfwSwapBuffers(m_WindowHandle);
	}

}