#pragma once

// 渲染器入口：目前只负责记录和查询当前图形 API，
// 上层的 Buffer、Shader 工厂通过它决定实例化哪个平台实现。
#include "RenderCommand.h"

namespace Petalume {

	

	// 渲染器的全局状态与入口；后续的 BeginScene / Submit 等接口会加在这里
	class Renderer
	{
	public:
		static void BeginScene();
		static void EndScene();

		static void Submit(const std::shared_ptr<VertexArray>& vertexArray);

		inline static RendererAPI::API GetAPI() { return RendererAPI::GetAPI(); }
	};


}