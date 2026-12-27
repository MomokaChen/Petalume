#pragma once

// 顶点 / 索引缓冲的抽象接口：上层只依赖这两个基类，
// 具体图形 API 的实现由 Create 工厂按当前 RendererAPI 选择。

namespace Petalume {

	// 顶点缓冲：保存顶点数据（位置、颜色、法线等），由具体后端负责上传到显存
	class VertexBuffer
	{
	public:
		virtual ~VertexBuffer() {}

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;

		// 工厂函数：根据当前渲染后端创建对应实现，后端不支持时返回 nullptr
		static VertexBuffer* Create(float* vertices, uint32_t size);
	};

	// 索引缓冲：保存顶点索引，配合 glDrawElements 复用顶点、减少重复数据
	class IndexBuffer
	{
	public:
		virtual ~IndexBuffer() {}

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;

		// 索引数量供绘制时传给 glDrawElements，不需要再单独计算
		virtual uint32_t GetCount() const = 0;

		// 工厂函数：与 VertexBuffer::Create 一样按当前后端创建实现
		static IndexBuffer* Create(uint32_t* indices, uint32_t size);	
	};

}