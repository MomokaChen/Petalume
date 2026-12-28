#include "plpch.h"
#include "Application.h"

#include "Petalume/Log.h"

#include <glad/glad.h>

#include "Input.h"

namespace Petalume {

// 功能与 Core.h 里的 PL_BIND_EVENT_FN 相同，只是这里显式绑定了 Application 类，属于遗留的重复定义
#define BIND_EVENT_FN(x) std::bind(&Application::x, this, std::placeholders::_1)

	Application* Application::s_Instance = nullptr;

	static GLenum ShaderDataTypeToOpenGLBaseType(ShaderDataType type)
	{
		switch (type)
		{
		case Petalume::ShaderDataType::Float:    return GL_FLOAT;
		case Petalume::ShaderDataType::Float2:   return GL_FLOAT;
		case Petalume::ShaderDataType::Float3:   return GL_FLOAT;
		case Petalume::ShaderDataType::Float4:   return GL_FLOAT;
		case Petalume::ShaderDataType::Mat3:     return GL_FLOAT;
		case Petalume::ShaderDataType::Mat4:     return GL_FLOAT;
		case Petalume::ShaderDataType::Int:      return GL_INT;
		case Petalume::ShaderDataType::Int2:     return GL_INT;
		case Petalume::ShaderDataType::Int3:     return GL_INT;
		case Petalume::ShaderDataType::Int4:     return GL_INT;
		case Petalume::ShaderDataType::Bool:     return GL_BOOL;
		}

		PL_CORE_ASSERT(false, "Unknown ShaderDataType!");
		return 0;
	}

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

		// 每个顶点 7 个 float：前 3 个是位置 (x, y, z)，后 4 个是颜色 (r, g, b, a)
		float vertices[3 * 7] = {
			-0.5f, -0.5f, 0.0f, 0.8f, 0.2f, 0.8f, 1.0f,
			 0.5f, -0.5f, 0.0f, 0.2f, 0.3f, 0.8f, 1.0f,
			 0.0f,  0.5f, 0.0f, 0.8f, 0.8f, 0.2f, 1.0f
		};

		m_VertexBuffer.reset(VertexBuffer::Create(vertices, sizeof(vertices)));

		{
			// 描述顶点数据的切分方式：布局中元素的声明顺序必须与着色器里的 location 顺序一致
			// （a_Position 对应 location 0，a_Color 对应 location 1）
			BufferLayout layout = {
				{ ShaderDataType::Float3, "a_Position" },
				{ ShaderDataType::Float4, "a_Color" }
			};

			// 布局保存在 VBO 中，之后可随时通过 GetLayout 取出
			m_VertexBuffer->SetLayout(layout);
		}

		// 遍历布局中的每个属性，统一调用 glVertexAttribPointer：
		// 下标依次作为 location，偏移和步长全部来自布局自动计算的结果
		uint32_t index = 0;
		const auto& layout = m_VertexBuffer->GetLayout();
		for (const auto& element : layout)
		{
			// 开启读取当前 VBO 的一个属性槽位，否则着色器里的这个输入永远是默认值
			glEnableVertexAttribArray(index);
			glVertexAttribPointer(index,
				element.GetComponentCount(),	// 分量数，如 vec3 -> 3、vec4 -> 4
				ShaderDataTypeToOpenGLBaseType(element.Type),
				element.Normalized ? GL_TRUE : GL_FALSE,
				layout.GetStride(),				// 相邻两个顶点之间的字节间距
				(const void*)element.Offset);	// 用指针形式传入属性在单个顶点内的字节偏移
			index++;
		}

		uint32_t indices[3] = { 0, 1, 2 };
		m_IndexBuffer.reset(IndexBuffer::Create(indices, sizeof(indices) / sizeof(uint32_t)));

		// 用原始字符串 R"(...)" 写 GLSL，省去手动转义换行和引号
		// 顶点着色器：location 与上方顶点属性下标一一对应，
		// 位置经 gl_Position 写入裁剪空间，颜色通过 v_Color 交给光栅化阶段插值
		std::string vertexSrc = R"(
			#version 330 core
			
			layout(location = 0) in vec3 a_Position;
			layout(location = 1) in vec4 a_Color;

			out vec3 v_Position;
			out vec4 v_Color;

			void main()
			{
				v_Position = a_Position;
				v_Color = a_Color;
				gl_Position = vec4(a_Position, 1.0);	
			}
		)";

		// 片元着色器：输出插值后的顶点颜色，三角形内部会呈现三个顶点颜色的平滑过渡
		std::string fragmentSrc = R"(
			#version 330 core
			
			layout(location = 0) out vec4 color;

			in vec3 v_Position;
			in vec4 v_Color;

			void main()
			{
				color = vec4(v_Position * 0.5 + 0.5, 1.0);
				color = v_Color;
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
			glDrawElements(GL_TRIANGLES, m_IndexBuffer->GetCount(), GL_UNSIGNED_INT, nullptr);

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