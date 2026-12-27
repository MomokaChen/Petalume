#include "plpch.h"

// 把 Dear ImGui 的 GLFW/OpenGL3 后端实现直接编译进引擎，由引擎统一维护编译选项，
// 避免客户端项目各自配置后端源码；GLAD 通过下面的宏告知后端使用 Glad 加载 GL 函数。
#define IMGUI_IMPL_OPENGL_LOADER_GLAD
#include "imgui_impl_opengl3.cpp"
#include "imgui_impl_glfw.cpp"