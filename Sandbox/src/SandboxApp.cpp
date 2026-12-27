#include <Petalume.h>

#include "imgui/imgui.h"

// 示例客户端应用：演示如何继承 Application、挂载自定义 Layer，并使用引擎的日志与事件系统。
// 引擎侧只负责调用 CreateApplication，因此换一个示例/游戏时只需替换本文件里的实现。


// 演示层：同时展示"轮询"和"事件"两种输入检测方式，便于对比它们的触发时机差异。
class ExampleLayer : public Petalume::Layer
{
public:
	ExampleLayer()
		: Layer("Example")
	{
	}

	// 每帧调用：轮询式检测，适合处理"按住期间持续生效"的逻辑
	void OnUpdate() override
	{
		if (Petalume::Input::IsKeyPressed(PL_KEY_TAB))
			PL_TRACE("Tab key is pressed (poll)!");
	}

	// 由 ImGuiLayer::Begin/End 之间调用，这里的内容会被画成一张 ImGui 窗口
	virtual void OnImGuiRender() override
	{
		ImGui::Begin("Test");
		ImGui::Text("Hello World");
		ImGui::End();
	}

	// 事件式检测：只在事件产生的那一帧触发一次，适合处理"按一下触发一次"的逻辑
	void OnEvent(Petalume::Event& event) override
	{
		if (event.GetEventType() == Petalume::EventType::KeyPressed)
		{
			Petalume::KeyPressedEvent& e = (Petalume::KeyPressedEvent&)event;
			if (e.GetKeyCode() == PL_KEY_TAB)
				PL_TRACE("Tab key is pressed (event)!");
			PL_TRACE("{0}", (char)e.GetKeyCode());
		}
	}

};

// 具体应用对象：构造期完成初始化与图层挂载，主循环由 Application::Run 负责
class Sandbox : public Petalume::Application
{
public:
	Sandbox()
	{
		PushLayer(new ExampleLayer());
	}

	~Sandbox()
	{

	}

};

// 引擎约定的入口：由引擎侧的 main 调用，返回客户端自己的 Application 实例
Petalume::Application* Petalume::CreateApplication()
{
	return new Sandbox();
}