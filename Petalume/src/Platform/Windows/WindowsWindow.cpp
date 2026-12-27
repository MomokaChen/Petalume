// WindowsWindow 的实现：初始化 GLFW、创建窗口与 OpenGL 上下文，并注册一组 GLFW 回调。
// 回调的作用是把"原生事件"翻译成引擎自定义的事件对象，再交给 Application 派发。
#include "plpch.h"
#include "WindowsWindow.h"

#include "Petalume/Events/ApplicationEvent.h"
#include "Petalume/Events/MouseEvent.h"
#include "Petalume/Events/KeyEvent.h"

#include "Platform/OpenGL/OpenGLContext.h"

namespace Petalume {

	// 进程级标记：GLFW 的初始化/终止是全局状态，多个窗口只能 init 一次
	static bool s_GLFWInitialized = false;

	// GLFW 自身错误回调：GLFW 的失败大多不抛异常，只能靠这个口子把错误打出来
	static void GLFWErrorCallback(int error, const char* description)
	{
		PL_CORE_ERROR("GLFW Error ({0}): {1}", error, description);
	}

	// 平台工厂：引擎层通过 Window::Create 拿到窗口，具体实现由各平台文件各自提供
	Window* Window::Create(const WindowProps& props)
	{
		return new WindowsWindow(props);
	}

	WindowsWindow::WindowsWindow(const WindowProps& props)
	{
		Init(props);
	}

	WindowsWindow::~WindowsWindow()
	{
		Shutdown();
	}

	void WindowsWindow::Init(const WindowProps& props)
	{
		m_Data.Title = props.Title;
		m_Data.Width = props.Width;
		m_Data.Height = props.Height;

		PL_CORE_INFO("Creating window {0} ({1}, {2})", props.Title, props.Width, props.Height);

		if (!s_GLFWInitialized)
		{
			// TODO: glfwTerminate on system shutdown
			// 首次创建窗口时才初始化 GLFW，并立刻注册错误回调，保证之后创建窗口失败也能被记录
			int success = glfwInit();
			PL_CORE_ASSERT(success, "Could not intialize GLFW!");

			glfwSetErrorCallback(GLFWErrorCallback);

			s_GLFWInitialized = true;
		}

		m_Window = glfwCreateWindow((int)props.Width, (int)props.Height, m_Data.Title.c_str(), nullptr, nullptr);

		// 上下文必须在窗口创建之后才能绑定；Init 内部会让 GL 上下文在当前线程生效
		m_Context = new OpenGLContext(m_Window);
		m_Context->Init();

		// 把本对象的状态挂到原生窗口上，下面的静态 lambda 回调通过它取回 m_Data
		glfwSetWindowUserPointer(m_Window, &m_Data);
		SetVSync(true);

		// Set GLFW callbacks
		// 下面每个回调都是无状态 lambda：通过用户指针取回 WindowData，构造引擎事件后回调出去。
		// 先更新缓存的尺寸再发事件，保证事件处理期间查询 GetWidth/GetHeight 已是新值。
		glfwSetWindowSizeCallback(m_Window, [](GLFWwindow* window, int width, int height)
			{
				WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
				data.Width = width;
				data.Height = height;

				WindowResizeEvent event(width, height);
				data.EventCallback(event);
			});

		// 关闭按钮：这里只发事件，是否真的退出由 Application 决定（方便以后做"确认退出"）
		glfwSetWindowCloseCallback(m_Window, [](GLFWwindow* window)
			{
				WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
				WindowCloseEvent event;
				data.EventCallback(event);
			});

		// 键盘：GLFW 用 action 区分按下/抬起/长按重复，这里映射成三种引擎事件；
		// 重复触发被表示成 KeyPressedEvent 且 repeatCount=1，方便上层区分"首帧按下"和"持续按住"。
		glfwSetKeyCallback(m_Window, [](GLFWwindow* window, int key, int scancode, int action, int mods)
			{
				WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

				switch (action)
				{
				case GLFW_PRESS:
				{
					KeyPressedEvent event(key, 0);
					data.EventCallback(event);
					break;
				}
				case GLFW_RELEASE:
				{
					KeyReleasedEvent event(key);
					data.EventCallback(event);
					break;
				}
				case GLFW_REPEAT:
				{
					KeyPressedEvent event(key, 1);
					data.EventCallback(event);
					break;
				}
				}
			});

		// 字符输入：与按键回调不同，这里拿到的是已按键盘布局和输入法翻译后的字符码，适合做文本输入
		glfwSetCharCallback(m_Window, [](GLFWwindow* window, unsigned int keycode)
			{
				WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

				KeyTypedEvent event(keycode);
				data.EventCallback(event);
			});

		// 鼠标按键：GLFW 的 button 编号与引擎宏（PL_MOUSE_BUTTON_*）一一对应，直接透传
		glfwSetMouseButtonCallback(m_Window, [](GLFWwindow* window, int button, int action, int mods)
			{
				WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

				switch (action)
				{
				case GLFW_PRESS:
				{
					MouseButtonPressedEvent event(button);
					data.EventCallback(event);
					break;
				}
				case GLFW_RELEASE:
				{
					MouseButtonReleasedEvent event(button);
					data.EventCallback(event);
					break;
				}
				}
			});

		// 滚轮：每帧偏移量，yOffset 为正表示向上滚；GLFW 给的是 double，事件里统一成 float
		glfwSetScrollCallback(m_Window, [](GLFWwindow* window, double xOffset, double yOffset)
			{
				WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

				MouseScrolledEvent event((float)xOffset, (float)yOffset);
				data.EventCallback(event);
			});

		// 光标位置：坐标原点在窗口客户区左上角、单位为像素，注意这里不是屏幕坐标
		glfwSetCursorPosCallback(m_Window, [](GLFWwindow* window, double xPos, double yPos)
			{
				WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

				MouseMovedEvent event((float)xPos, (float)yPos);
				data.EventCallback(event);
			});
	}

	void WindowsWindow::Shutdown()
	{
		// 只销毁原生窗口；GLFW 全局状态保留到进程退出（目前没有 glfwTerminate）
		glfwDestroyWindow(m_Window);
	}

	void WindowsWindow::OnUpdate()
	{
		// 顺序很重要：先处理事件（可能触发 resize/close 等逻辑），再提交后台缓冲
		glfwPollEvents();
		m_Context->SwapBuffers();
	}

	void WindowsWindow::SetVSync(bool enabled)
	{
		// glfwSwapInterval(1) 让 SwapBuffers 等待垂直同步，避免撕裂同时限制帧率；0 表示不限制
		if (enabled)
			glfwSwapInterval(1);
		else
			glfwSwapInterval(0);

		m_Data.VSync = enabled;
	}

	bool WindowsWindow::IsVSync() const
	{
		return m_Data.VSync;
	}

}