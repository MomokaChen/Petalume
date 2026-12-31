#include "plpch.h"
#include "Renderer.h"

namespace Petalume {

	// 场景数据在进程生命周期内常驻；BeginScene 每帧会覆盖其中的矩阵
	Renderer::SceneData* Renderer::m_SceneData = new Renderer::SceneData;

	void Renderer::BeginScene(OrthographicCamera& camera)
	{
		// 在场景开始时缓存一次相机矩阵，本帧后续所有 Submit 共用
		m_SceneData->ViewProjectionMatrix = camera.GetViewProjectionMatrix();
	}

	void Renderer::EndScene()
	{
		// 预留：后续可在这里做批次刷新、渲染统计等收尾工作
	}

	void Renderer::Submit(const std::shared_ptr<Shader>& shader, const std::shared_ptr<VertexArray>& vertexArray)
	{
		// uniform 上传作用于当前绑定的 program，所以必须先 Bind 再上传
		shader->Bind();
		// 把当前帧的 ViewProjection 传给顶点着色器，顶点位置才会被相机变换
		shader->UploadUniformMat4("u_ViewProjection", m_SceneData->ViewProjectionMatrix);
		// 绑定顶点数组（含 VBO / EBO 与属性配置），然后发出索引绘制命令
		vertexArray->Bind();
		RenderCommand::DrawIndexed(vertexArray);
	}
}
