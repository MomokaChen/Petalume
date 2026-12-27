#include "plpch.h"
#include "Log.h"

#include "spdlog/sinks/stdout_color_sinks.h"

namespace Petalume {

	// 静态成员必须在某个 .cpp 中定义一次，否则链接阶段找不到符号
	std::shared_ptr<spdlog::logger> Log::s_CoreLogger;
	std::shared_ptr<spdlog::logger> Log::s_ClientLogger;

	void Log::Init()
	{
		// 格式串：%^ 与 %$ 之间是带颜色的部分，%T 为时间，%n 为 logger 名，%v 为日志正文
		spdlog::set_pattern("%^[%T] %n: %v%$");

		// stdout_color_mt 是线程安全的多实例 logger，名字同时也是日志前缀
		s_CoreLogger = spdlog::stdout_color_mt("PETALUME");
		s_CoreLogger->set_level(spdlog::level::trace);

		s_ClientLogger = spdlog::stdout_color_mt("APP");
		s_ClientLogger->set_level(spdlog::level::trace);
	}

}