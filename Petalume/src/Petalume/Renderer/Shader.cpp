// OpenGL 着色器程序实现：把顶点/片元源码分别编译，再链接成一个 program。
// 编译或链接失败时打印 GL 信息日志并断言，让着色器错误在开发期立刻暴露。
#include "plpch.h"
#include "Shader.h"

#include <glad/glad.h>

#include <glm/gtc/type_ptr.hpp>

namespace Petalume {
	Shader::Shader(const std::string& vertexSrc, const std::string& fragmentSrc) {
		// 创建空的顶点着色器对象，此时还没关联任何代码
		GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);

		// 把源码交给 GL；std::string::c_str() 保证以 '\0' 结尾，所以长度参数可以传 0（按 C 字符串读取）
		const GLchar* source = vertexSrc.c_str();
		glShaderSource(vertexShader, 1, &source, 0);

		// 编译顶点着色器
		glCompileShader(vertexShader);

		// 编译结果只能用 glGetShaderiv 查回来，失败时要取出信息日志才能知道是哪一行出错
		GLint isCompiled = 0;
		glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &isCompiled);
		if (isCompiled == GL_FALSE)
		{
			GLint maxLength = 0;
			glGetShaderiv(vertexShader, GL_INFO_LOG_LENGTH, &maxLength);

			// maxLength 包含结尾的 '\0'，按这个长度申请缓冲区才能装下完整日志
			std::vector<GLchar> infoLog(maxLength);
			glGetShaderInfoLog(vertexShader, maxLength, &maxLength, &infoLog[0]);

			// 编译失败的着色器没有用处，先释放避免泄漏
			glDeleteShader(vertexShader);

			PL_CORE_ERROR("{0}", infoLog.data());
			PL_CORE_ASSERT(false, "Vertex shader compilation failure!");
			return;
		}

		// 创建空的片元着色器对象
		GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

		// 片元源码同样以 C 字符串方式交给 GL
		source = fragmentSrc.c_str();
		glShaderSource(fragmentShader, 1, &source, 0);

		// 编译片元着色器
		glCompileShader(fragmentShader);

		glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &isCompiled);
		if (isCompiled == GL_FALSE)
		{
			GLint maxLength = 0;
			glGetShaderiv(fragmentShader, GL_INFO_LOG_LENGTH, &maxLength);

			// 同上：maxLength 已包含结尾 '\0'
			std::vector<GLchar> infoLog(maxLength);
			glGetShaderInfoLog(fragmentShader, maxLength, &maxLength, &infoLog[0]);

			// 失败路径上两个着色器对象都要释放，否则会泄漏 GL 资源
			glDeleteShader(fragmentShader);
			glDeleteShader(vertexShader);

			PL_CORE_ERROR("{0}", infoLog.data());
			PL_CORE_ASSERT(false, "Fragment shader compilation failure!");
			return;
		}

		// 两个着色器都编译成功后，创建 program 并把它们挂上去；链接阶段才会检查
		// 顶点输出与片元输入是否匹配（attribute/varying 不匹配在这里报错）。
		m_RendererID = glCreateProgram();
		GLuint program = m_RendererID;

		// 把着色器对象附加到 program
		glAttachShader(program, vertexShader);
		glAttachShader(program, fragmentShader);

		// 链接成可执行的 GPU 程序
		glLinkProgram(program);

		// 注意这里查的是 program 的状态，用 glGetProgram* 而不是 glGetShader*
		GLint isLinked = 0;
		glGetProgramiv(program, GL_LINK_STATUS, (int*)&isLinked);
		if (isLinked == GL_FALSE)
		{
			GLint maxLength = 0;
			glGetProgramiv(program, GL_INFO_LOG_LENGTH, &maxLength);

			// maxLength 已包含结尾 '\0'
			std::vector<GLchar> infoLog(maxLength);
			glGetProgramInfoLog(program, maxLength, &maxLength, &infoLog[0]);

			// 链接失败时 program 和两个着色器对象都要清理，避免泄漏
			glDeleteProgram(program);
			glDeleteShader(vertexShader);
			glDeleteShader(fragmentShader);

			PL_CORE_ERROR("{0}", infoLog.data());
			PL_CORE_ASSERT(false, "Shader link failure!");
			return;
		}

		// 链接成功后解除附加：program 已持有自己的副本，继续挂着只会让着色器对象无法被回收
		glDetachShader(program, vertexShader);
		glDetachShader(program, fragmentShader);
	}

	Shader::~Shader()
	{
		// 只删除 program；已解绑的着色器对象在 program 释放后由 GL 回收
		glDeleteProgram(m_RendererID);
	}

	void Shader::Bind() const
	{
		// 把该 program 设为当前使用的管线，之后的绘制调用都会走它
		glUseProgram(m_RendererID);
	}

	void Shader::Unbind() const
	{
		// 0 表示解绑当前 program，回到"无程序"状态
		glUseProgram(0);
	}

	void Shader::UploadUniformMat4(const std::string& name, const glm::mat4& matrix)
	{
		// 按名字查找 uniform 位置；找不到会返回 -1，上传会被静默忽略
		GLint location = glGetUniformLocation(m_RendererID, name.c_str());
		// 参数依次为：位置、矩阵个数、是否转置、数据指针；
		// GL_FALSE 表示不转置（列主序），glm 默认就是列主序，所以直接传数据指针即可
		glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
	}
}
