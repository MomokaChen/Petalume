#pragma once

// OpenGL 的缓冲实现：封装 VBO / EBO 的创建、绑定与释放，
// 由 Buffer.h 中的工厂根据 RendererAPI 实例化。

#include "Petalume/Renderer/Buffer.h"

namespace Petalume {

	// 顶点缓冲的 OpenGL 实现，内部持有一个 VBO 句柄
	class OpenGLVertexBuffer : public VertexBuffer
	{
	public:
		OpenGLVertexBuffer(float* vertices, uint32_t size);
		virtual ~OpenGLVertexBuffer();

		virtual void Bind() const override;
		virtual void Unbind() const override;

		virtual const BufferLayout& GetLayout() const override { return m_Layout; }
		virtual void SetLayout(const BufferLayout& layout) override { m_Layout = layout; }
	private:
		uint32_t m_RendererID;
		BufferLayout m_Layout;	// 顶点布局，由上层 SetLayout 设置，配置顶点属性时再取出来
	};

	// 索引缓冲的 OpenGL 实现，额外记录索引数量供绘制时使用
	class OpenGLIndexBuffer : public IndexBuffer
	{
	public:
		OpenGLIndexBuffer(uint32_t* indices, uint32_t count);
		virtual ~OpenGLIndexBuffer();

		virtual void Bind() const;
		virtual void Unbind() const;

		virtual uint32_t GetCount() const { return m_Count; }
	private:
		uint32_t m_RendererID;
		uint32_t m_Count;
	};

}