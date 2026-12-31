#pragma once

// 着色器程序的引擎级封装：对外隐藏 OpenGL program 的创建/绑定细节。
// 当前只支持用源码字符串构建，后续可扩展成从 .glsl 文件加载。

#include <string>
#include <glm/glm.hpp>

namespace Petalume {

	// 一个已编译并链接完成的 GL program；析构时自动释放，保证不泄漏 GPU 资源。
	class  Shader
	{
	public:
		Shader(const std::string& vertexSrc, const std::string& fragmentSrc);
		~Shader();

		// 绘制前绑定、绘制后解绑；program 的使用是全局状态，切换着色器时不要忘记重新 Bind
		void Bind() const;
		void Unbind()const;

		// 按变量名向当前绑定的 program 上传 mat4 uniform（调用前需先 Bind）
		void UploadUniformMat4(const std::string& name, const glm::mat4& matrix);
	private:
		uint32_t m_RendererID;		// GL program 对象句柄（实际类型为 GLuint）
	};
}