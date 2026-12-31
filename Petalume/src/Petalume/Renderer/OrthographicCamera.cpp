#include "plpch.h"
#include "OrthographicCamera.h"

#include <glm/gtc/matrix_transform.hpp>

namespace Petalume {

	// 用 glm::ortho 构建正交投影：近平面 -1、远平面 1，Z 在 [-1, 1] 内的物体都会保留；
	// 视图矩阵初始为单位矩阵，相当于相机位于原点且没有旋转。
	OrthographicCamera::OrthographicCamera(float left, float right, float bottom, float top)
		: m_ProjectionMatrix(glm::ortho(left, right, bottom, top, -1.0f, 1.0f)), m_ViewMatrix(1.0f)
	{
		m_ViewProjectionMatrix = m_ProjectionMatrix * m_ViewMatrix;
	}

	void OrthographicCamera::RecalculateViewMatrix()
	{
		// 相机的世界变换 = 平移 × 绕 Z 轴旋转（列向量约定下，顶点先旋转再平移）
		glm::mat4 transform = glm::translate(glm::mat4(1.0f), m_Position) *
			glm::rotate(glm::mat4(1.0f), glm::radians(m_Rotation), glm::vec3(0, 0, 1));

		// 视图矩阵是相机变换的逆：相机向右移动等价于世界向左移动
		m_ViewMatrix = glm::inverse(transform);
		// 顶点最终要乘的是 ViewProjection = 投影 × 视图
		m_ViewProjectionMatrix = m_ProjectionMatrix * m_ViewMatrix;
	}

}
