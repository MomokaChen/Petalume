#pragma once

// 渲染器入口：目前只负责记录和查询当前图形 API，
// 上层的 Buffer、Shader 工厂通过它决定实例化哪个平台实现。

namespace Petalume {

	// 当前支持的图形后端；None 用于表示尚未初始化或不可用
	enum class RendererAPI
	{
		None = 0, OpenGL = 1
	};

	// 渲染器的全局状态与入口；后续的 BeginScene / Submit 等接口会加在这里
	class Renderer
	{
	public:
		// 工厂函数通过它判断应该创建哪个后端的实现
		inline static RendererAPI GetAPI() { return s_RendererAPI; }
	private:
		static RendererAPI s_RendererAPI;
	};


}