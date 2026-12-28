#pragma once

// 顶点 / 索引缓冲的抽象接口：上层只依赖这两个基类，
// 具体图形 API 的实现由 Create 工厂按当前 RendererAPI 选择。

namespace Petalume {

	// 着色器属性的数据类型：既决定占用字节数，也决定传给 glVertexAttribPointer 的分量个数与 GL 类型
	enum class ShaderDataType
	{
		None = 0, Float, Float2, Float3, Float4, Mat3, Mat4, Int, Int2, Int3, Int4, Bool
	};

	// 返回该类型在内存中占用的总字节数（如 Float3 = 3 * 4 = 12 字节）
	static uint32_t ShaderDataTypeSize(ShaderDataType type)
	{
		switch (type)
		{
		case ShaderDataType::Float:    return 4;
		case ShaderDataType::Float2:   return 4 * 2;
		case ShaderDataType::Float3:   return 4 * 3;
		case ShaderDataType::Float4:   return 4 * 4;
		case ShaderDataType::Mat3:     return 4 * 3 * 3;
		case ShaderDataType::Mat4:     return 4 * 4 * 4;
		case ShaderDataType::Int:      return 4;
		case ShaderDataType::Int2:     return 4 * 2;
		case ShaderDataType::Int3:     return 4 * 3;
		case ShaderDataType::Int4:     return 4 * 4;
		case ShaderDataType::Bool:     return 1;
		}

		PL_CORE_ASSERT(false, "Unknown ShaderDataType!");
		return 0;
	}

	// 描述顶点布局中的单个属性（如 a_Position、a_Color）：
	// 记录它在单个顶点里的位置和大小，供上层生成 glVertexAttribPointer 的参数
	struct BufferElement
	{
		std::string Name;		// 属性名，目前仅作标识，尚未用于按名字查 location
		ShaderDataType Type;	// 逻辑类型，决定分量数与 GL 基础类型
		uint32_t Size;			// 该属性占用的字节数
		uint32_t Offset;		// 相对单个顶点起始地址的字节偏移，由 BufferLayout 计算
		bool Normalized;		// 是否把整数分量归一化到 [0, 1] 或 [-1, 1]

		BufferElement() {}

		// 构造时由类型自动算出 Size，Offset 留给 BufferLayout 统一填充
		BufferElement(ShaderDataType type, const std::string& name, bool normalized = false)
			: Name(name), Type(type), Size(ShaderDataTypeSize(type)), Offset(0), Normalized(normalized)
		{
		}

		// 该属性由几个基本分量组成（Float3 -> 3，Float4 -> 4），对应 glVertexAttribPointer 的 size
		uint32_t GetComponentCount() const
		{
			switch (Type)
			{
			case ShaderDataType::Float:   return 1;
			case ShaderDataType::Float2:  return 2;
			case ShaderDataType::Float3:  return 3;
			case ShaderDataType::Float4:  return 4;
			case ShaderDataType::Mat3:    return 3 * 3;
			case ShaderDataType::Mat4:    return 4 * 4;
			case ShaderDataType::Int:     return 1;
			case ShaderDataType::Int2:    return 2;
			case ShaderDataType::Int3:    return 3;
			case ShaderDataType::Int4:    return 4;
			case ShaderDataType::Bool:    return 1;
			}

			PL_CORE_ASSERT(false, "Unknown ShaderDataType!");
			return 0;
		}
	};

	// 描述一个顶点在内存中的排列方式：VBO 本身只是一串字节，
	// 布局负责把它拆成若干属性，并算出每个属性的偏移与顶点总步长（stride）
	class BufferLayout
	{
	public:
		BufferLayout() {}

		// 支持花括号初始化列表，按元素声明顺序计算偏移与步长
		BufferLayout(const std::initializer_list<BufferElement>& elements)
			: m_Elements(elements)
		{
			CalculateOffsetsAndStride();
		}

		// 步长 = 单个顶点占用的总字节数，传给 glVertexAttribPointer 的 stride
		inline uint32_t GetStride() const { return m_Stride; }
		inline const std::vector<BufferElement>& GetElements() const { return m_Elements; }

		// 提供 begin/end，使 BufferLayout 可以直接用于范围 for 遍历每个属性
		std::vector<BufferElement>::iterator begin() { return m_Elements.begin(); }
		std::vector<BufferElement>::iterator end() { return m_Elements.end(); }
		std::vector<BufferElement>::const_iterator begin() const { return m_Elements.begin(); }
		std::vector<BufferElement>::const_iterator end() const { return m_Elements.end(); }
	private:
		// 顺序累加每个属性的大小：前面的元素作为后面元素的偏移基准，
		// 累加总和即为步长（例如 Float3 + Float4 => 偏移 0 / 12，步长 28）
		void CalculateOffsetsAndStride()
		{
			uint32_t offset = 0;
			m_Stride = 0;
			for (auto& element : m_Elements)
			{
				element.Offset = offset;
				offset += element.Size;
				m_Stride += element.Size;
			}
		}
	private:
		std::vector<BufferElement> m_Elements;
		uint32_t m_Stride = 0;
	};

	// 顶点缓冲：保存顶点数据（位置、颜色、法线等），由具体后端负责上传到显存
	class VertexBuffer
	{
	public:
		virtual ~VertexBuffer() {}

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;

		virtual const BufferLayout& GetLayout() const = 0;
		virtual void SetLayout(const BufferLayout& layout) = 0;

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