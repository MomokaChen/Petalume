#include "plpch.h"
#include "Application.h"

#include "Petalume/Log.h"

#include "Petalume/Renderer/Renderer.h"

#include "Input.h"

namespace Petalume {

// 功能与 Core.h 里的 PL_BIND_EVENT_FN 相同，只是这里显式绑定了 Application 类，属于遗留的重复定义
#define BIND_EVENT_FN(x) std::bind(&Application::x, this, std::placeholders::_1)

	Application* Application::s_Instance = nullptr;

	Application::Application()
		// 相机的可视矩形：宽 3.2、高 1.8（16:9），原点在屏幕中心
		: m_Camera(-1.6f, 1.6f, -0.9f, 0.9f)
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

		// 三角形：通过 VertexArray 抽象管理 VAO；VAO 负责把顶点缓冲和索引缓冲打包在一起
		m_VertexArray.reset(VertexArray::Create());

		// 每个顶点 7 个 float：前 3 个是位置 (x, y, z)，后 4 个是颜色 (r, g, b, a)
		float vertices[3 * 7] = {
			-0.5f, -0.5f, 0.0f, 0.8f, 0.2f, 0.8f, 1.0f,
			 0.5f, -0.5f, 0.0f, 0.2f, 0.3f, 0.8f, 1.0f,
			 0.0f,  0.5f, 0.0f, 0.8f, 0.8f, 0.2f, 1.0f
		};

		// 创建 VBO 并设置布局；AddVertexBuffer 会读取该布局生成顶点属性配置
		std::shared_ptr<VertexBuffer> vertexBuffer;
		vertexBuffer.reset(VertexBuffer::Create(vertices, sizeof(vertices)));
		BufferLayout layout = {
			{ ShaderDataType::Float3, "a_Position" },
			{ ShaderDataType::Float4, "a_Color" }
		};
		vertexBuffer->SetLayout(layout);
		m_VertexArray->AddVertexBuffer(vertexBuffer);

		// 创建 EBO 并交给 VAO 托管，绘制时通过 GetIndexBuffer()->GetCount() 取索引数量
		uint32_t indices[3] = { 0, 1, 2 };
		std::shared_ptr<IndexBuffer> indexBuffer;
		indexBuffer.reset(IndexBuffer::Create(indices, sizeof(indices) / sizeof(uint32_t)));
		m_VertexArray->SetIndexBuffer(indexBuffer);

		// 蓝色正方形：第二个 VAO，只有位置属性（无颜色），配纯色片元着色器
		m_SquareVA.reset(VertexArray::Create());

		// 四个顶点按左上→右上→右下→左下的顺序排列
		float squareVertices[3 * 4] = {
			-0.75f, -0.75f, 0.0f,
			 0.75f, -0.75f, 0.0f,
			 0.75f,  0.75f, 0.0f,
			-0.75f,  0.75f, 0.0f
		};

		std::shared_ptr<VertexBuffer> squareVB;
		squareVB.reset(VertexBuffer::Create(squareVertices, sizeof(squareVertices)));
		// 只有位置属性，着色器里只需 a_Position 一个 location
		squareVB->SetLayout({
			{ ShaderDataType::Float3, "a_Position" }
			});
		m_SquareVA->AddVertexBuffer(squareVB);

		// 6 个索引 = 两个三角形拼成一个正方形：0-1-2 和 2-3-0
		uint32_t squareIndices[6] = { 0, 1, 2, 2, 3, 0 };
		std::shared_ptr<IndexBuffer> squareIB;
		squareIB.reset(IndexBuffer::Create(squareIndices, sizeof(squareIndices) / sizeof(uint32_t)));
		m_SquareVA->SetIndexBuffer(squareIB);

		// 用原始字符串 R"(...)" 写 GLSL，省去手动转义换行和引号
		// 顶点着色器：location 与上方顶点属性下标一一对应，
		// u_ViewProjection 是每帧由 Renderer::Submit 上传的相机矩阵，
		// 位置先被它变换再写入 gl_Position，颜色通过 v_Color 交给光栅化阶段插值
		std::string vertexSrc = R"(
			#version 330 core
			
			layout(location = 0) in vec3 a_Position;
			layout(location = 1) in vec4 a_Color;

			uniform mat4 u_ViewProjection;

			out vec3 v_Position;
			out vec4 v_Color;

			void main()
			{
				v_Position = a_Position;
				v_Color = a_Color;
				gl_Position = u_ViewProjection * vec4(a_Position, 1.0);	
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

		// 编译并链接两个着色器，生成 GPU 程序；用 shared_ptr 管理，析构时释放 GL 资源
		m_Shader.reset(new Shader(vertexSrc, fragmentSrc));

		// 蓝色正方形的着色器：顶点着色器只接收位置（同样经 u_ViewProjection 变换），
		// 片元着色器直接输出固定蓝色
		std::string blueShaderVertexSrc = R"(
			#version 330 core
			
			layout(location = 0) in vec3 a_Position;

			uniform mat4 u_ViewProjection;

			out vec3 v_Position;

			void main()
			{
				v_Position = a_Position;
				gl_Position = u_ViewProjection * vec4(a_Position, 1.0);		
			}
		)";

		std::string blueShaderFragmentSrc = R"(
			#version 330 core
			
			layout(location = 0) out vec4 color;

			in vec3 v_Position;

			void main()
			{
				color = vec4(0.2, 0.3, 0.8, 1.0);
			}
		)";

		m_BlueShader.reset(new Shader(blueShaderVertexSrc, blueShaderFragmentSrc));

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
			RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.1f, 1 });
			RenderCommand::Clear();

			// 演示相机变换：把相机移到 (0.5, 0.5) 并旋转 45°，
			// 相当于整个场景反向平移并旋转；实际项目里由相机控制器在图层更新时驱动
			m_Camera.SetPosition({ 0.5f, 0.5f, 0.0f });
			m_Camera.SetRotation(45.0f);

			// 开始场景：缓存当前相机的 ViewProjection 矩阵，供本帧所有 Submit 使用
			Renderer::BeginScene(m_Camera);

			// Submit 内部依次完成：绑定着色器 → 上传 u_ViewProjection → 绑定 VAO → 绘制
			Renderer::Submit(m_BlueShader, m_SquareVA);
			Renderer::Submit(m_Shader, m_VertexArray);

			Renderer::EndScene();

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