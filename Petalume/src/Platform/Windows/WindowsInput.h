#pragma once

// Input 的 Windows 平台实现：直接向 GLFW 轮询键鼠的"当前状态"，不依赖事件系统。
// 由 WindowsInput.cpp 中的静态实例注入到 Input 单例，上层只调用 Input::IsKeyPressed 等静态接口。

#include "Petalume/Input.h"

namespace Petalume {

	// 实现 Input 的纯虚接口，全部通过 GLFW 查询原生窗口状态；无额外成员状态。
	class WindowsInput :public Input 
	{
	protected:
		virtual bool IsKeyPressedImpl(int keycode) override;

		virtual bool IsMouseButtonPressedImpl(int button) override;
		virtual std::pair<float, float> GetMousePositionImpl() override;
		virtual float GetMouseXImpl() override;
		virtual float GetMouseYImpl() override;
	};
}

