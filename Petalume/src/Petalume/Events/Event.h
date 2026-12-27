#pragma once

// 事件系统基类与分发器：定义事件类型枚举、类别位标记，以及按类型分发事件的模板机制。
// 具体事件（窗口/键盘/鼠标）分别在 ApplicationEvent.h、KeyEvent.h、MouseEvent.h 中派生。

#include "Petalume/Core.h"
#include "plpch.h"



namespace Petalume {

	// Events in Petalume are currently blocking, meaning when an event occurs it
	// immediately gets dispatched and must be dealt with right then an there.
	// For the future, a better strategy might be to buffer events in an event
	// bus and process them during the "event" part of the update stage.

	/*Petalume中的事件当前是阻塞式的，这意味着当一个事件发生时，它会被立即分发，并且必须当场处理。
		未来，更好的方案可能是将事件缓冲到事件总线中，在更新阶段的「事件处理」环节统一处理。*/

	// 事件的类型标识：分发器拿它和 GetStaticType() 比对来判断事件是否匹配
	enum class EventType
	{
		None = 0,
		WindowClose, WindowResize, WindowFocus, WindowLostFocus, WindowMoved,
		AppTick, AppUpdate, AppRender,
		KeyPressed, KeyReleased, KeyTyped,
		MouseButtonPressed, MouseButtonReleased, MouseMoved, MouseScrolled
	};

	// 事件类别用位标记表示，一个事件可以同时属于多个类别（如键盘事件同时属于 Input），
	// 便于按类别整体过滤，而不是逐一判断具体类型
	enum EventCategory
	{
		None = 0,
		EventCategoryApplication	= BIT(0),
		EventCategoryInput			= BIT(1),
		EventCategoryKeyboard		= BIT(2),
		EventCategoryMouse			= BIT(3),
		EventCategoryMouseButton	= BIT(4)
	};

// 每个具体事件类里写一次这两个宏，就能补齐静态类型/运行时类型/名字/类别这些样板代码：
// GetStaticType 供分发器做编译期已知的类型比较，GetEventType 则是虚函数版本的同一信息。
#define EVENT_CLASS_TYPE(type) static EventType GetStaticType() { return EventType::##type; }\
								virtual EventType GetEventType() const override { return GetStaticType(); }\
								virtual const char* GetName() const override { return #type; }

// 类别以位或组合传入，例如 EventCategoryKeyboard | EventCategoryInput
#define EVENT_CLASS_CATEGORY(category) virtual int GetCategoryFlags() const override { return category; }

	// 所有事件的公共基类；Handled 是“事件是否已被处理”的开关，置 true 后可阻止事件继续向下传递
	class PETALUME_API Event
	{
	public:
		bool Handled = false;

		virtual EventType GetEventType() const = 0;
		virtual const char* GetName() const = 0;
		virtual int GetCategoryFlags() const = 0;
		virtual std::string ToString() const { return GetName(); }

		// 按位与非零判断是否属于某类别（含组合类别）
		inline bool IsInCategory(EventCategory category)
		{
			return GetCategoryFlags() & category;
		}
	};

	// 事件分发器：把“判断事件类型 + 转成具体类型 + 调用处理函数”这段重复逻辑封装起来，
	// 使用方只需 Dispatcher.Dispatch<具体事件>(处理函数) 一行。
	class EventDispatcher
	{
		template<typename T>
		using EventFn = std::function<bool(T&)>;
	public:
		EventDispatcher(Event& event): m_Event(event)
		{
		}

		// 类型匹配时才把基类引用强转为具体事件类型并调用处理函数；
		// 返回 true 表示类型匹配（不论处理函数返回什么），处理函数的返回值会成为 Event::Handled。
		template<typename T>
		bool Dispatch(EventFn<T> func)
		{
			if (m_Event.GetEventType() == T::GetStaticType())
			{
				// 这里依赖 EVENT_CLASS_TYPE 保证类型正确，故用 C 风格转换免去 dynamic_cast 开销
				m_Event.Handled = func(*(T*)&m_Event);
				return true;
			}
			return false;
		}
	private:
		Event& m_Event;
	};

	// 让事件可以直接被 spdlog 等基于 ostream 的输出使用
	inline std::ostream& operator<<(std::ostream& os, const Event& e)
	{
		return os << e.ToString();
	}
}
