#pragma once

// 图层栈：用一个 vector 同时管理普通层（Layer）和覆盖层（Overlay），并保证覆盖层永远在普通层之上。
// Application 每帧按下标顺序遍历它来驱动 OnUpdate / OnImGuiRender。

#include "Petalume/Core.h"
#include "Layer.h"

#include <vector>

namespace Petalume {

	class PETALUME_API LayerStack
	{
	public:
		LayerStack();
		~LayerStack();

		void PushLayer(Layer* layer);
		void PushOverlay(Layer* overlay);
		void PopLayer(Layer* layer);
		void PopOverlay(Layer* overlay);

		// 提供迭代器是为了能直接写 for (Layer* l : stack) 遍历，且不需要暴露内部容器
		std::vector<Layer*>::iterator begin() { return m_Layers.begin(); }
		std::vector<Layer*>::iterator end() { return m_Layers.end(); }
	private:
		std::vector<Layer*> m_Layers;
		// 普通层插入位置的分界线：[0, m_LayerInsertIndex) 是普通层，之后是覆盖层
		unsigned int m_LayerInsertIndex = 0;
	};

}