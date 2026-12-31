#pragma once

// 渲染器入口：负责场景级渲染流程（BeginScene / Submit / EndScene），
// 底层绘制命令通过 RenderCommand 转发给当前 RendererAPI。
#include "RenderCommand.h"

#include "OrthographicCamera.h"
#include "Shader.h"

namespace Petalume {

	// 渲染器的全局状态与入口；BeginScene / EndScene 包住一帧里所有 Submit，
	// 期间共享同一份场景数据（目前是相机算出的 ViewProjection 矩阵）。
	class Renderer
	{
	public:
		static void BeginScene(OrthographicCamera& camera);
		static void EndScene();

		// 提交一次绘制：绑定着色器、上传当前帧的相机矩阵，再交给 RenderCommand 绘制
		static void Submit(const std::shared_ptr<Shader>& shader, const std::shared_ptr<VertexArray>& vertexArray);

		inline static RendererAPI::API GetAPI() { return RendererAPI::GetAPI(); }

	private:
		// 一帧内所有绘制共享的场景数据，由 BeginScene 填充
		struct SceneData
		{
			glm::mat4 ViewProjectionMatrix;  // 当前相机的投影 × 视图矩阵
		};

		static SceneData* m_SceneData;  // 静态场景数据，生命周期贯穿整个进程
	};

}
