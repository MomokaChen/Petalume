#pragma once

#include "Petalume/Layer.h"


#include "Petalume/Events/ApplicationEvent.h"
#include "Petalume/Events/KeyEvent.h"
#include "Petalume/Events/MouseEvent.h"

namespace Petalume {

	class PETALUME_API ImGuiLayer : public Layer
	{
	public:
		ImGuiLayer();
		~ImGuiLayer();

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnImGuiRender() override;

		void Begin();
		void End();
	private:
		float m_Time = 0.0f;
	};

}