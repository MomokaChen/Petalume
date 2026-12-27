#pragma once

#include "Petalume/Layer.h"

// 把 Dear ImGui 接入引擎的图层：作为 overlay 常驻在 Layer 栈顶层，
// 负责初始化/关闭 ImGui 后端，并每帧包住所有 Layer 的 OnImGuiRender 调用。


#include "Petalume/Events/ApplicationEvent.h"
#include "Petalume/Events/KeyEvent.h"
#include "Petalume/Events/MouseEvent.h"

namespace Petalume {

	// 只负责 ImGui 的生命周期与新帧调度；具体 UI 由各业务 Layer 在 OnImGuiRender 里绘制。
	// 由 Application 构造时创建并 PushOverlay，保证它排在普通 Layer 之后渲染（UI 覆盖在场景之上）。
	class PETALUME_API ImGuiLayer : public Layer
	{
	public:
		ImGuiLayer();
		~ImGuiLayer();

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnImGuiRender() override;

		// Begin/End 由 Application::Run 每帧成对调用，中间夹着所有 Layer 的 OnImGuiRender：
		// 先开新帧，最后统一 Render + 渲染绘制数据，避免每个 Layer 自己管理帧边界。
		void Begin();
		void End();
	private:
		float m_Time = 0.0f;		// 预留的帧时间累计值，目前未参与任何逻辑
	};

}