#include <Petalume.h>

#include "imgui/imgui.h"


class ExampleLayer : public Petalume::Layer
{
public:
	ExampleLayer()
		: Layer("Example")
	{
	}

	void OnUpdate() override
	{
		if (Petalume::Input::IsKeyPressed(PL_KEY_TAB))
			PL_TRACE("Tab key is pressed (poll)!");
	}

	virtual void OnImGuiRender() override
	{
		ImGui::Begin("Test");
		ImGui::Text("Hello World");
		ImGui::End();
	}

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

Petalume::Application* Petalume::CreateApplication()
{
	return new Sandbox();
}