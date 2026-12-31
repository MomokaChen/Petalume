#pragma once

// 应用（Application）类：引擎的顶层对象，持有窗口、图层栈与主循环，是整个程序的驱动中心。
// 客户端通过继承它并在子类构造函数里 PushLayer 来搭建自己的游戏。

#include "Core.h"

#include "Window.h"
#include "Petalume/LayerStack.h"
#include "Petalume/Events/Event.h"
#include "Petalume/Events/ApplicationEvent.h"

#include "Petalume/ImGui/ImGuiLayer.h"
#include "Petalume/Renderer/Shader.h"
#include "Petalume/Renderer/Buffer.h"
#include "Petalume/Renderer/VertexArray.h"

#include "Petalume/Renderer/OrthographicCamera.h"

namespace Petalume {

	class PETALUME_API Application
	{
	public:
		Application();
		virtual ~Application();

		// 主循环：每帧更新图层、渲染 ImGui 并轮询窗口事件，直到 m_Running 变为 false
		void Run();
		void OnEvent(Event& e);

		void PushLayer(Layer* layer);
		void PushOverlay(Layer* layer);

		inline Window& GetWindow() { return *m_Window; }

		// 全局单例访问点，便于在任意位置拿到当前应用（构造时断言保证只有一个实例）
		inline static Application& Get() { return *s_Instance; }

	private:
		bool OnWindowClose(WindowCloseEvent& e);
		std::unique_ptr<Window> m_Window;	// 独占所有权，随 Application 析构自动释放
		ImGuiLayer* m_ImGuiLayer;			// 由 LayerStack 托管释放，这里只保留裸指针用于每帧 Begin/End
		bool m_Running = true;				// 主循环开关，收到关闭事件后置为 false
		LayerStack m_LayerStack;

		std::shared_ptr<Shader> m_Shader;		// 三角形使用的渐变着色器
		std::shared_ptr<VertexArray> m_VertexArray;	// 三角形的 VAO

		std::shared_ptr<Shader> m_BlueShader;	// 蓝色正方形使用的纯色着色器
		std::shared_ptr<VertexArray> m_SquareVA;	// 蓝色正方形的 VAO

		OrthographicCamera m_Camera;	// 正交相机：每帧通过 Renderer::BeginScene 提供 ViewProjection 矩阵
	private:
		static Application* s_Instance;
	};

	// To be defined in CLIENT
	// 由客户端实现，EntryPoint.h 中的 main 通过它拿到具体应用对象
	Application* CreateApplication();

}