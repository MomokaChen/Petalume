#pragma once

// 图层（Layer）抽象：把渲染、UI、游戏逻辑等相互独立的部分拆成可叠加的层，由 LayerStack 统一驱动。
// 开发者通常继承 Layer 并重写需要的回调，而不是直接修改 Application。

#include "Petalume/Core.h"
#include "Petalume/Events/Event.h"

namespace Petalume {

	// 一个 Layer 代表一次逻辑分组（如游戏层、ImGui 层）；
	// 所有回调默认空实现，子类只重写关心的那几个即可。
	class PETALUME_API Layer
	{
	public:
		Layer(const std::string& name = "Layer");
		virtual ~Layer();

		// 由 Application::PushLayer/PushOverlay 调用，此时可以安全地初始化资源
		virtual void OnAttach() {}
		// 移除图层时调用，用于释放资源；注意此时析构还没发生
		virtual void OnDetach() {}
		// 每帧调用，用于更新逻辑
		virtual void OnUpdate() {}
		// 在 ImGui 帧的 Begin/End 之间调用，用于绘制调试 UI
		virtual void OnImGuiRender() {}
		// 事件从最上层开始向下传递，返回前可设置 Event::Handled 阻断继续传递
		virtual void OnEvent(Event& event) {}

		inline const std::string& GetName() const { return m_DebugName; }
	protected:
		std::string m_DebugName;	// 仅用于调试/日志标识
	};

}