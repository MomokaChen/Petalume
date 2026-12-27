#pragma once

// 核心平台头：定义符号导出宏 PETALUME_API、断言宏，以及 BIT / 事件绑定等通用工具宏。
// 几乎所有公开头都会包含它，改动这里会影响整个工程的编译方式与 ABI。

#ifdef PL_PLATFORM_WINDOWS
	#if PL_DYNAMIC_LINK
		#ifdef PL_BUILD_DLL
			// 引擎自身编译 DLL 时导出符号
			#define PETALUME_API __declspec(dllexport)
		#else
			// 客户端使用引擎 DLL 时以导入方式引用符号
			#define PETALUME_API __declspec(dllimport)
		#endif
#else
	// 静态链接（PL_DYNAMIC_LINK 为 0）时不需要任何修饰
	#define PETALUME_API
#endif

#else
	#error Petalume only supports Windows!
#endif

// 仅在 Debug 构建下打开断言：Release 里断言宏会展开为空。
// 因此断言表达式里不要写有副作用的语句（Release 下根本不会执行）；失败时 __debugbreak() 直接触发断点便于定位调用栈。
#ifdef PL_DEBUG
	#define PL_ENABLE_ASSERTS
#endif

#ifdef PL_ENABLE_ASSERTS
	// PL_ASSERT 用 client logger（客户端代码使用），PL_CORE_ASSERT 用 core logger（引擎内部使用），
	// 这样看日志前缀就能区分是引擎出错还是游戏逻辑出错。
	#define PL_ASSERT(x, ...) { if(!(x)) { PL_ERROR("Assertion Failed: {0}", __VA_ARGS__); __debugbreak(); } }
	#define PL_CORE_ASSERT(x, ...) { if(!(x)) { PL_CORE_ERROR("Assertion Failed: {0}", __VA_ARGS__); __debugbreak(); } }
#else
	#define PL_ASSERT(x, ...)
	#define PL_CORE_ASSERT(x, ...)
#endif

// 把位序号转换为位掩码，用于事件类别（EventCategory）这类“一位一个类别”的标记
#define BIT(x) (1 << x)

// 把成员函数绑定为只接收一个事件参数的可调用对象，this 指针由宏自动捕获；
// 常用于把 Application::OnEvent、OnWindowClose 之类的成员函数注册为回调。
#define PL_BIND_EVENT_FN(fn) std::bind(&fn, this, std::placeholders::_1)