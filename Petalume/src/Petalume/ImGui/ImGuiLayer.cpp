// ImGuiLayer 的实现：初始化 ImGui 上下文与 GLFW/OpenGL3 后端，并封装每帧的 Begin/End。
// 后端绑定依赖引擎已经创建好的窗口和 OpenGL 上下文，所以这段代码只能在窗口初始化之后执行。
#include "plpch.h"
#include "ImGuiLayer.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "Petalume/Application.h"

// TEMPORARY
#include <GLFW/glfw3.h>
#include <glad/glad.h>

namespace Petalume {

	ImGuiLayer::ImGuiLayer()
		: Layer("ImGuiLayer")
	{
	}

	ImGuiLayer::~ImGuiLayer()
	{
	}

	void ImGuiLayer::OnAttach()
	{
		// 创建 ImGui 全局上下文；IMGUI_CHECKVERSION 用于在头文件与实现版本不一致时立刻报错
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO(); (void)io;
		// 这些 ConfigFlags 决定编辑器级能力：键盘导航 + 可停靠窗口 + 多视口（把面板拖出主窗口）
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;       // 键盘导航
		//io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // 手柄导航
		io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;           // 窗口停靠
		io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;         // 多视口 / 独立平台窗口
		//io.ConfigFlags |= ImGuiConfigFlags_ViewportsNoTaskBarIcons;
		//io.ConfigFlags |= ImGuiConfigFlags_ViewportsNoMerge;

		// 使用内置的暗色主题，省去手写配色
		ImGui::StyleColorsDark();
		//ImGui::StyleColorsClassic();

		// 开启多视口后，ImGui 会创建额外的平台窗口；把圆角与背景 alpha 拉成硬边不透明，
		// 才能让拖出来的面板看起来和普通原生窗口一致。
		ImGuiStyle& style = ImGui::GetStyle();
		if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
		{
			style.WindowRounding = 0.0f;
			style.Colors[ImGuiCol_WindowBg].w = 1.0f;
		}

		Application& app = Application::Get();
		GLFWwindow* window = static_cast<GLFWwindow*>(app.GetWindow().GetNativeWindow());

		// 后端初始化顺序固定为 平台(Glfw) -> 渲染器(OpenGL3)；
		// 第二个参数 true 表示让后端接管 GLFW 的回调链，从而自动把输入喂给 ImGui。
		// 版本字符串必须与当前 GL 上下文一致（这里是 4.1 core），否则着色器创建会失败。
		ImGui_ImplGlfw_InitForOpenGL(window, true);
		ImGui_ImplOpenGL3_Init("#version 410");
	}

	void ImGuiLayer::OnDetach()
	{
		// 关闭顺序与初始化相反：先渲染器、再平台后端，最后销毁 ImGui 上下文
		ImGui_ImplOpenGL3_Shutdown();
		ImGui_ImplGlfw_Shutdown();
		ImGui::DestroyContext();
	}

	void ImGuiLayer::Begin()
	{
		// 两个后端各自开始新帧，之后才能调用 ImGui::NewFrame() 构建 UI，顺序不能颠倒
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();
	}

	void ImGuiLayer::End()
	{
		ImGuiIO& io = ImGui::GetIO();
		Application& app = Application::Get();
		// 手动同步显示尺寸：窗口 resize 时 ImGui 需要知道新的分辨率来布局与裁剪
		io.DisplaySize = ImVec2((float)app.GetWindow().GetWidth(), (float)app.GetWindow().GetHeight());

		// 先把这一帧的 UI 数据编译成绘制列表，再交给 OpenGL3 后端真正提交绘制
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		// 多视口模式下面板可能位于其他原生窗口，渲染时需要切换到对应上下文；
		// 因此先保存主上下文，渲染完平台窗口后再切换回来，避免后续绘制跑到错误的上下文里。
		if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
		{
			GLFWwindow* backup_current_context = glfwGetCurrentContext();
			ImGui::UpdatePlatformWindows();
			ImGui::RenderPlatformWindowsDefault();
			glfwMakeContextCurrent(backup_current_context);
		}
	}

	void ImGuiLayer::OnImGuiRender()
	{
		// 引擎自带的调试入口：直接显示 ImGui 的示例窗口，方便对照控件用法
		static bool show = true;
		ImGui::ShowDemoWindow(&show);
	}

}