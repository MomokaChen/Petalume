// 图形上下文的平台/后端无关接口：窗口只持有一个 GraphicsContext 指针，
// 具体是 OpenGL 还是其他后端由平台层决定，从而把渲染 API 的差异隔离在实现类里。
#pragma once

namespace Petalume {

	// 抽象基类，只定义生命周期上的两个动作，避免上层直接接触 GLFW/GL 之类的具体 API。
	class GraphicsContext
	{
	public:
		// 创建/激活上下文并完成渲染 API 的函数加载，必须在窗口就绪后调用
		virtual void Init() = 0;
		// 每帧末尾提交并呈现当前帧
		virtual void SwapBuffers() = 0;
	};

}