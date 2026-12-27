#include "plpch.h"
#include "Layer.h"

namespace Petalume {

	// 参数名与头文件里的 name 不一致是历史遗留，这里的 debugName 就是图层名字
	Layer::Layer(const std::string& debugName)
		: m_DebugName(debugName)
	{
	}

	// 析构保持空实现：资源释放交给 OnDetach 或子类析构，避免在基类里做假设
	Layer::~Layer()
	{

	}

}