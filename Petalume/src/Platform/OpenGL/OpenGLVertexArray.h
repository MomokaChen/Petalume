#pragma once

// OpenGL 的顶点数组实现：封装 VAO 的创建、绑定、销毁，
// 以及向其中挂载 VBO / EBO 并配置顶点属性的过程。

#include "Petalume/Renderer/VertexArray.h"

namespace Petalume {

	// 顶点数组的 OpenGL 实现，内部保存 VAO 句柄以及挂载的缓冲
	class OpenGLVertexArray : public VertexArray
	{
	public:
		OpenGLVertexArray();
		virtual ~OpenGLVertexArray();

		virtual void Bind() const override;
		virtual void Unbind() const override;

		virtual void AddVertexBuffer(const std::shared_ptr<VertexBuffer>& vertexBuffer) override;
		virtual void SetIndexBuffer(const std::shared_ptr<IndexBuffer>& indexBuffer) override;

		virtual const std::vector<std::shared_ptr<VertexBuffer>>& GetVertexBuffers() const { return m_VertexBuffers; }
		virtual const std::shared_ptr<IndexBuffer>& GetIndexBuffer() const { return m_IndexBuffer; }
	private:
		uint32_t m_RendererID;								// VAO 对象句柄
		std::vector<std::shared_ptr<VertexBuffer>> m_VertexBuffers;	// 挂载的顶点缓冲，必须持有所有权以免被提前销毁
		std::shared_ptr<IndexBuffer> m_IndexBuffer;			// 索引缓冲，可由 GetIndexBuffer 取出用于绘制
	};

}