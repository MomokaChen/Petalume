#include "plpch.h"
#include "OpenGLVertexArray.h"

#include <glad/glad.h>

namespace Petalume {

	// 把引擎的 ShaderDataType 映射到 OpenGL 的基础类型；
	// 仅在这里出现 GL_* 常量，其他上层代码不直接接触 OpenGL 类型
	static GLenum ShaderDataTypeToOpenGLBaseType(ShaderDataType type)
	{
		switch (type)
		{
		case Petalume::ShaderDataType::Float:    return GL_FLOAT;
		case Petalume::ShaderDataType::Float2:   return GL_FLOAT;
		case Petalume::ShaderDataType::Float3:   return GL_FLOAT;
		case Petalume::ShaderDataType::Float4:   return GL_FLOAT;
		case Petalume::ShaderDataType::Mat3:     return GL_FLOAT;
		case Petalume::ShaderDataType::Mat4:     return GL_FLOAT;
		case Petalume::ShaderDataType::Int:      return GL_INT;
		case Petalume::ShaderDataType::Int2:     return GL_INT;
		case Petalume::ShaderDataType::Int3:     return GL_INT;
		case Petalume::ShaderDataType::Int4:     return GL_INT;
		case Petalume::ShaderDataType::Bool:     return GL_BOOL;
		}

		PL_CORE_ASSERT(false, "Unknown ShaderDataType!");
		return 0;
	}

	OpenGLVertexArray::OpenGLVertexArray()
	{
		// 使用 DSA 接口直接创建 VAO，后续所有属性配置都记录在这个对象上
		glCreateVertexArrays(1, &m_RendererID);
	}

	OpenGLVertexArray::~OpenGLVertexArray()
	{
		glDeleteVertexArrays(1, &m_RendererID);
	}

	void OpenGLVertexArray::Bind() const
	{
		glBindVertexArray(m_RendererID);
	}

	void OpenGLVertexArray::Unbind() const
	{
		glBindVertexArray(0);
	}

	void OpenGLVertexArray::AddVertexBuffer(const std::shared_ptr<VertexBuffer>& vertexBuffer)
	{
		// 没有布局就不知道该怎样解析顶点数据，这里直接断言提醒调用方先 SetLayout
		PL_CORE_ASSERT(vertexBuffer->GetLayout().GetElements().size(), "Vertex Buffer has no layout!");

		// 属性配置是记录到“当前绑定的 VAO”上的，所以必须先绑定本 VAO 再绑定 VBO
		glBindVertexArray(m_RendererID);
		vertexBuffer->Bind();

		// 按布局顺序生成顶点属性：下标即 location，偏移与步长来自布局的自动计算。
		// 这里的 glVertexAttribPointer 会同时把当前 VBO 记录进本 VAO，
		// 因此之后即使再绑别的缓冲，属性也仍然指向正确的 VBO。
		uint32_t index = 0;
		const auto& layout = vertexBuffer->GetLayout();
		for (const auto& element : layout)
		{
			glEnableVertexAttribArray(index);
			glVertexAttribPointer(index,
				element.GetComponentCount(),
				ShaderDataTypeToOpenGLBaseType(element.Type),
				element.Normalized ? GL_TRUE : GL_FALSE,
				layout.GetStride(),
				(const void*)element.Offset);
			index++;
		}

		// 保存 shared_ptr，保证缓冲在 VAO 使用期间不会被销毁
		m_VertexBuffers.push_back(vertexBuffer);
	}

	void OpenGLVertexArray::SetIndexBuffer(const std::shared_ptr<IndexBuffer>& indexBuffer)
	{
		// EBO 的绑定同样属于 VAO 状态，绑定后会被记录在 VAO 上
		glBindVertexArray(m_RendererID);
		indexBuffer->Bind();

		m_IndexBuffer = indexBuffer;
	}

}