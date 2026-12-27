#include "plpch.h"
#include "LayerStack.h"

namespace Petalume {

	LayerStack::LayerStack()
	{
	}

	// 栈本身负责释放图层，所以 Push 进来的图层不要在外面的代码里重复 delete
	LayerStack::~LayerStack()
	{
		for (Layer* layer : m_Layers)
			delete layer;
	}

	void LayerStack::PushLayer(Layer* layer)
	{
		// 插到分界线位置而不是尾部，保证普通层始终排在所有覆盖层之前
		m_Layers.emplace(m_Layers.begin() + m_LayerInsertIndex, layer);
		m_LayerInsertIndex++;
	}

	void LayerStack::PushOverlay(Layer* overlay)
	{
		// 覆盖层直接追加到末尾，即永远处于普通层之上
		m_Layers.emplace_back(overlay);
	}

	void LayerStack::PopLayer(Layer* layer)
	{
		auto it = std::find(m_Layers.begin(), m_Layers.end(), layer);
		if (it != m_Layers.end())
		{
			m_Layers.erase(it);
			// 只在找到并删除后才收缩分界线，避免索引与容器错位
			m_LayerInsertIndex--;
		}
	}

	void LayerStack::PopOverlay(Layer* overlay)
	{
		auto it = std::find(m_Layers.begin(), m_Layers.end(), overlay);
		if (it != m_Layers.end())
			m_Layers.erase(it);
	}

}