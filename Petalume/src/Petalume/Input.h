#pragma once

// 输入查询接口：以静态函数形式对外提供“当前按键/鼠标状态”的询问式接口（轮询风格），
// 与事件系统互补——事件适合响应“变化”，这里适合每帧查询“持续按住”等状态。

#include "Petalume/Core.h"

namespace Petalume {

	// 静态门面 + 虚函数实现的分层结构：静态函数保持调用简洁（Input::IsKeyPressed），
	// 具体实现由平台子类覆盖 *_Impl，s_Instance 由平台实现文件在初始化时赋值。
	class PETALUME_API Input {

	public:
		inline static bool IsKeyPressed(int keycode) { return s_Instance->IsKeyPressedImpl(keycode); }

		inline static bool IsMouseButtonPressed(int button) { return s_Instance->IsMouseButtonPressedImpl(button); }
		inline static std::pair<float, float> GetMousePosition() { return s_Instance->GetMousePositionImpl(); }
		inline static float GetMouseX() { return s_Instance->GetMouseXImpl(); }
		inline static float GetMouseY() { return s_Instance->GetMouseYImpl(); }
	protected:
		// 纯虚实现入口，供 WindowsInput 之类的平台实现覆盖
		virtual bool IsKeyPressedImpl(int keycode) = 0;

		virtual bool IsMouseButtonPressedImpl(int button) = 0;
		virtual std::pair<float, float> GetMousePositionImpl() = 0;
		virtual float GetMouseXImpl() = 0;
		virtual float GetMouseYImpl() = 0;
	private:
		static Input* s_Instance;
	};
}