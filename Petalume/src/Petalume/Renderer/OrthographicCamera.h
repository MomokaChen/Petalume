#pragma once

// 正交相机：通过正交投影与视图矩阵把世界坐标变换到裁剪空间。
// 与透视投影不同，正交投影不会近大远小，适合 2D 渲染与调试视角。

#include <glm/glm.hpp>

namespace Petalume {

	// 相机本身不持有 GL 资源，只维护投影矩阵、视图矩阵以及位置 / 旋转状态。
	class OrthographicCamera
	{
	public:
		// left / right / bottom / top 定义相机在正交投影下能看到的矩形范围（世界单位）
		OrthographicCamera(float left, float right, float bottom, float top);

		const glm::vec3& GetPosition() const { return m_Position; }
		// 修改位置后必须重算视图矩阵，否则渲染结果不会跟着更新
		void SetPosition(const glm::vec3& position) { m_Position = position; RecalculateViewMatrix(); }

		float GetRotation() const { return m_Rotation; }
		// 旋转以角度为单位（绕 Z 轴），内部转弧度；同样需要重算视图矩阵
		void SetRotation(float rotation) { m_Rotation = rotation; RecalculateViewMatrix(); }

		const glm::mat4& GetProjectionMatrix() const { return m_ProjectionMatrix; }
		const glm::mat4& GetViewMatrix() const { return m_ViewMatrix; }
		const glm::mat4& GetViewProjectionMatrix() const { return m_ViewProjectionMatrix; }
	private:
		// 根据当前的位置和旋转重新计算视图矩阵及其与投影矩阵的乘积
		void RecalculateViewMatrix();
	private:
		glm::mat4 m_ProjectionMatrix;      // 投影矩阵：决定可见范围
		glm::mat4 m_ViewMatrix;            // 视图矩阵：相机世界变换的逆
		glm::mat4 m_ViewProjectionMatrix;  // 投影 × 视图，顶点着色器实际使用的变换

		glm::vec3 m_Position = { 0.0f, 0.0f, 0.0f };  // 相机在世界空间的位置
		float m_Rotation = 0.0f;                       // 绕 Z 轴的旋转角度（度）
	};

}
