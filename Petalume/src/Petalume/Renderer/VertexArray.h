#pragma once

// 顶点数组（VAO）的抽象接口：把“顶点缓冲 + 布局 + 索引缓冲”打包成一个绘制对象，
// 绘制时只需绑定它，具体图形 API 的实现由 Create 工厂选择。

#include <memory>
#include "Petalume/Renderer/Buffer.h"

namespace Petalume {

	// 顶点数组对象：持有若干顶点缓冲和至多一个索引缓冲，
	// 并从每个顶点缓冲的布局生成对应的顶点属性配置
	class VertexArray
	{
	public:
		virtual ~VertexArray() {}

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;

		// 添加顶点缓冲时会读取它的 BufferLayout 并配置顶点属性
		virtual void AddVertexBuffer(const std::shared_ptr<VertexBuffer>& vertexBuffer) = 0;
		// 设置索引缓冲，供 glDrawElements 使用
		virtual void SetIndexBuffer(const std::shared_ptr<IndexBuffer>& indexBuffer) = 0;

		virtual const std::vector<std::shared_ptr<VertexBuffer>>& GetVertexBuffers() const = 0;
		virtual const std::shared_ptr<IndexBuffer>& GetIndexBuffer() const = 0;

		// 工厂函数：根据当前渲染后端创建对应实现
		static VertexArray* Create();
	};

}