// WindowsInput 的实现：用 glfwGetKey / glfwGetMouseButton / glfwGetCursorPos 做状态轮询。
// 每次查询都要先从 Application 拿到窗口，再转成 GLFWwindow*，因此调用点应避免过高频的重复查询。
#include "plpch.h"
#include "WindowsInput.h"

#include "Petalume/Application.h"
#include <GLFW/glfw3.h>

namespace Petalume {

	// 定义 Input 的静态实例指针，等于在这里把平台实现"注册"进引擎：只有 Windows 平台会编译本文件
	Input* Input::s_Instance = new WindowsInput();

	bool WindowsInput::IsKeyPressedImpl(int keycode) 
	{
		// 轮询模式下拿不到 scancode/mods，只能得到"当前是否按住"
		auto window = static_cast<GLFWwindow*>(Application::Get().GetWindow().GetNativeWindow());
		auto state = glfwGetKey(window, keycode);
		// REPEAT 表示系统认为的"按住持续触发"，这里也视为已按下，避免长按被判定为松开
		return state == GLFW_PRESS || state == GLFW_REPEAT;
	}

	bool WindowsInput::IsMouseButtonPressedImpl(int button)
	{
		auto window = static_cast<GLFWwindow*>(Application::Get().GetWindow().GetNativeWindow());
		auto state = glfwGetMouseButton(window, button);
		return state == GLFW_PRESS;
	}

	std::pair<float, float> WindowsInput::GetMousePositionImpl()
	{
		// 返回窗口客户区坐标（原点左上、单位像素）；GLFW 回调给的是 double，这里统一转成 float
		auto window = static_cast<GLFWwindow*>(Application::Get().GetWindow().GetNativeWindow());
		double xpos, ypos;
		glfwGetCursorPos(window, &xpos, &ypos);

		return { (float)xpos, (float)ypos };
	}

	float WindowsInput::GetMouseXImpl()
	{
		// 复用同一次位置查询，保证 X/Y 两次调用取自同一帧的同一份数据
		auto [x, y] = GetMousePositionImpl();
		return x;
	}

	float WindowsInput::GetMouseYImpl()
	{
		auto [x, y] = GetMousePositionImpl();
		return y;
	}
}

