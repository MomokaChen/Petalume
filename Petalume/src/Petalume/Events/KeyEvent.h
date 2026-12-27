#pragma once

// 键盘事件定义：按下（含重复计数）、抬起、字符输入三种，均继承自 KeyEvent 共享键码信息。
// 键码使用 KeyCodes.h 中的 PL_KEY_* 常量，与 GLFW 的键值一一对应。

#include "Event.h"


namespace Petalume {

	// 键盘事件公共基类：统一持有键码并声明属于键盘+输入类别，本身不设具体 EventType
	class PETALUME_API KeyEvent : public Event
	{
	public:
		inline int GetKeyCode() const { return m_KeyCode; }

		EVENT_CLASS_CATEGORY(EventCategoryKeyboard | EventCategoryInput)
	protected:
		// 受保护构造：只允许派生类创建，避免直接实例化抽象基类
		KeyEvent(int keycode)
			: m_KeyCode(keycode) {
		}

		int m_KeyCode;
	};

	// 按键按下：repeatCount 表示按住不放时系统产生的重复次数，0 为首次按下，
	// 用它可以让监听者区分“刚按下”和“长按连发”
	class PETALUME_API KeyPressedEvent : public KeyEvent
	{
	public:
		KeyPressedEvent(int keycode, int repeatCount)
			: KeyEvent(keycode), m_RepeatCount(repeatCount) {
		}

		inline int GetRepeatCount() const { return m_RepeatCount; }

		std::string ToString() const override
		{
			std::stringstream ss;
			ss << "KeyPressedEvent: " << m_KeyCode << " (" << m_RepeatCount << " repeats)";
			return ss.str();
		}

		EVENT_CLASS_TYPE(KeyPressed)
	private:
		int m_RepeatCount;
	};

	// 按键抬起
	class PETALUME_API KeyReleasedEvent : public KeyEvent
	{
	public:
		KeyReleasedEvent(int keycode)
			: KeyEvent(keycode) {
		}

		std::string ToString() const override
		{
			std::stringstream ss;
			ss << "KeyReleasedEvent: " << m_KeyCode;
			return ss.str();
		}

		EVENT_CLASS_TYPE(KeyReleased)
	};

	// 字符输入：与 KeyPressed 的区别是它携带的是实际输入的字符（受键盘布局和大小写影响），
	// 适合用于文本输入框这类场景
	class PETALUME_API KeyTypedEvent : public KeyEvent
	{
	public:
		KeyTypedEvent(int keycode)
			: KeyEvent(keycode) {
		}

		std::string ToString() const override
		{
			std::stringstream ss;
			ss << "KeyTypedEvent: " << m_KeyCode;
			return ss.str();
		}

		EVENT_CLASS_TYPE(KeyTyped)
	};
}