#include "plpch.h"
#include "Application.h"

#include "Petalume/Log.h"

#include <glad/glad.h>

#include "Input.h"

namespace Petalume {

// 功能与 Core.h 里的 PL_BIND_EVENT_FN 相同，只是这里显式绑定了 Application 类，属于遗留的重复定义
#define BIND_EVENT_FN(x) std::bind(&Application::x, this, std::placeholders::_1)

	Application* Application::s_Instance = nullptr;

	Application::Application()
	{
		// 断言保证全局只有一个 Application，否则 Get() 返回的实例会与预期不符
		PL_CORE_ASSERT(!s_Instance, "Application already exists!");
		s_Instance = this;

		m_Window = std::unique_ptr<Window>(Window::Create());
		// 把窗口产生的原生事件回调到 Application::OnEvent，再向下分发给各图层
		m_Window->SetEventCallback(BIND_EVENT_FN(OnEvent));

		// ImGui 作为覆盖层加入：绘制时位于普通层之上，接收事件时也最先拿到（见 OnEvent 的倒序遍历）
		m_ImGuiLayer = new ImGuiLayer();
		PushOverlay(m_ImGuiLayer);

		// 以下为测试用的三角形：创建 VAO/VBO/EBO 并写入顶点与索引数据，暂时直接写在构造函数里
		glGenVertexArrays(1, &m_VertexArray);
		glBindVertexArray(m_VertexArray);

		glGenBuffers(1, &m_VertexBuffer);
		glBindBuffer(GL_ARRAY_BUFFER, m_VertexBuffer);

		float vertices[3 * 3] = {
			-0.5f, -0.5f, 0.0f,
			 0.5f, -0.5f, 0.0f,
			 0.0f,  0.5f, 0.0f
		};

		glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

		// 顶点属性 0：vec3 位置，紧密排列无间隔
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);

		glGenBuffers(1, &m_IndexBuffer);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_IndexBuffer);

		unsigned int indices[3] = { 0, 1, 2 };
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

		// 用原始字符串 R"(...)" 写 GLSL，省去手动转义换行和引号
		// 顶点着色器：属性 0 对应上面 glVertexAttribPointer 的 index 0，
		// 直接把模型坐标写进裁剪空间；v_Position 交给片元着色器并在光栅化时插值
		std::string vertexSrc = R"(
			#version 330 core
			
			layout(location = 0) in vec3 a_Position;

			out vec3 v_Position;

			void main()
			{
				v_Position = a_Position;
				gl_Position = vec4(a_Position, 1.0);	
			}
		)";

		// 片元着色器：把插值后的顶点位置从 [-1, 1] 映射到 [0, 1] 作为 RGB，
		// 所以三角形的三个角会呈现不同颜色，用来确认插值确实生效
		std::string fragmentSrc = R"(
			#version 330 core
			
			layout(location = 0) out vec4 color;

			in vec3 v_Position;

			void main()
			{
				color = vec4(v_Position * 0.5 + 0.5, 1.0);
			}
		)";

		// 编译并链接两个着色器，生成 GPU 程序；用 unique_ptr 管理，析构时释放 GL 资源
		m_Shader.reset(new Shader(vertexSrc, fragmentSrc));

	}

	Application::~Application()
	{
	}

	void Application::PushLayer(Layer* layer)
	{
		m_LayerStack.PushLayer(layer);
		// 入栈后立即通知，保证层在第一次 OnUpdate 之前已完成初始化
		layer->OnAttach();
	}

	void Application::PushOverlay(Layer* layer)
	{
		m_LayerStack.PushOverlay(layer);
		layer->OnAttach();
	}

	void Application::OnEvent(Event& e)
	{
		// 先让应用自身处理（如窗口关闭），这一步不消耗事件
		EventDispatcher dispatcher(e);
		dispatcher.Dispatch<WindowCloseEvent>(BIND_EVENT_FN(OnWindowClose));

		// 从最上层（末尾）向前遍历，保证 UI/覆盖层优先于普通层收到事件；
		// 一旦某层把 Handled 置为 true 就停止，避免事件穿透到下层逻辑
		for (auto it = m_LayerStack.end(); it != m_LayerStack.begin(); )
		{
			(*--it)->OnEvent(e);
			if (e.Handled)
				break;
		}
	}

	void Application::Run()
	{
		while (m_Running)
		{
			glClearColor(0.1f, 0.1f, 0.1f, 1);
			glClear(GL_COLOR_BUFFER_BIT);

			// 绘制前必须绑定着色器程序，glDrawElements 才会使用它处理顶点和像素
			m_Shader->Bind();
			// 临时示例：每帧重绘测试三角形
			glBindVertexArray(m_VertexArray);
			glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, nullptr);

			for (Layer* layer : m_LayerStack)
				layer->OnUpdate();

			// ImGui 的 Begin/End 必须包住所有图层的 OnImGuiRender，
			// 否则各层提交的控件不会进入同一帧的绘制数据
			m_ImGuiLayer->Begin();
			for (Layer* layer : m_LayerStack)
				layer->OnImGuiRender();
			m_ImGuiLayer->End();

			// 由窗口实现负责交换缓冲和处理原生事件，必须放在最后
			m_Window->OnUpdate();

		}
	}

	bool Application::OnWindowClose(WindowCloseEvent& e)
	{
		// 返回 true 表示事件已处理，主循环下一轮条件判断即退出
		m_Running = false;
		return true;
	}


}