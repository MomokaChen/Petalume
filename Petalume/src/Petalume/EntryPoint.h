#pragma once

// 引擎入口点：由 Petalume.h 统一包含，让客户端不必自己写 main 函数。
// 这里用 extern 前置声明而不是包含 Application.h，避免与 Petalume.h 形成循环包含。

#ifdef PL_PLATFORM_WINDOWS

// 由客户端应用实现并返回自己的 Application 子类实例
extern Petalume::Application* Petalume::CreateApplication();

int main(int argc, char** argv)
{
	// 必须在任何 PL_* 日志宏之前初始化，否则 core/client logger 为空指针
	Petalume::Log::Init();
	PL_CORE_WARN("Initialized Log!");
	int a = 5;
	PL_INFO("Hello! Var={0}", a);

	// 引擎持有并驱动应用生命周期：创建 -> 跑主循环 -> 手动释放
	auto app = Petalume::CreateApplication();
	app->Run();
	delete app;
}

#endif