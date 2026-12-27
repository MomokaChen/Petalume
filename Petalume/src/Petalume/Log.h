#pragma once

// 日志系统封装：基于 spdlog 提供 core / client 两套 logger，并暴露 PL_* 宏给调用方使用。
// 只在启动时调用一次 Log::Init()，之后各处直接用宏，避免到处传 logger 指针。

#include "Core.h"
#include "spdlog/spdlog.h"
#include "spdlog/fmt/ostr.h"

namespace Petalume {

	// 双 logger 设计：core logger 输出引擎内部日志，client logger 输出游戏/客户端日志，
	// 两者名字不同，方便在控制台里区分来源，也便于将来分别设置等级或写入文件。
	class PETALUME_API  Log
	{
	public:
		static void Init();

		// 返回引用而不是 shared_ptr 副本，减少调用时的原子引用计数开销
		inline static std::shared_ptr<spdlog::logger>& GetCoreLogger() { return s_CoreLogger; }
		inline static std::shared_ptr<spdlog::logger>& GetClientLogger() { return s_ClientLogger; }
	private:
		static std::shared_ptr<spdlog::logger> s_CoreLogger;
		static std::shared_ptr<spdlog::logger> s_ClientLogger;
	};

}

// Core log macros
// 引擎内部代码使用这组宏（PL_CORE_*），宏内写全 ::Petalume::Log 以避免客户端命名空间冲突
#define PL_CORE_TRACE(...)    ::Petalume::Log::GetCoreLogger()->trace(__VA_ARGS__)
#define PL_CORE_INFO(...)     ::Petalume::Log::GetCoreLogger()->info(__VA_ARGS__)
#define PL_CORE_WARN(...)     ::Petalume::Log::GetCoreLogger()->warn(__VA_ARGS__)
#define PL_CORE_ERROR(...)    ::Petalume::Log::GetCoreLogger()->error(__VA_ARGS__)
#define PL_CORE_FATAL(...)    ::Petalume::Log::GetCoreLogger()->fatal(__VA_ARGS__)

// Client log macros
// 客户端（游戏）代码使用这组不带 CORE 的宏，日志会带上 "APP" 前缀
#define PL_TRACE(...)	      ::Petalume::Log::GetClientLogger()->trace(__VA_ARGS__)
#define PL_INFO(...)	      ::Petalume::Log::GetClientLogger()->info(__VA_ARGS__)
#define PL_WARN(...)	      ::Petalume::Log::GetClientLogger()->warn(__VA_ARGS__)
#define PL_ERROR(...)	      ::Petalume::Log::GetClientLogger()->error(__VA_ARGS__)
#define PL_FATAL(...)	      ::Petalume::Log::GetClientLogger()->fatal(__VA_ARGS__)