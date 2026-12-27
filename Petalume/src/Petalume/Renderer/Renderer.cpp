#include "plpch.h"
#include "Renderer.h"

namespace Petalume {

	// 当前固定使用 OpenGL；如果以后支持多后端，这里改为运行时检测或由客户端指定
	RendererAPI Renderer::s_RendererAPI = RendererAPI::OpenGL;
}