#include <Petalume.h>


class ExampleLayer : public Petalume::Layer
{
public:
	ExampleLayer()
		: Layer("Example")
	{
	}

	void OnUpdate() override
	{
		PL_INFO("ExampleLayer::Update");
	}

	void OnEvent(Petalume::Event& event) override
	{
		PL_TRACE("{0}", event.ToString());
	}

};

class Sandbox : public Petalume::Application
{
public:
	Sandbox()
	{
		PushLayer(new ExampleLayer());
		PushOverlay(new Petalume::ImGuiLayer());
	}

	~Sandbox()
	{

	}

};

Petalume::Application* Petalume::CreateApplication()
{
	return new Sandbox();
}