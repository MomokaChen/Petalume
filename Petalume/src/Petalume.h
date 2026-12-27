#pragma once

// 引擎对客户端暴露的统一入口头文件：客户端项目只需要 #include "Petalume.h" 即可拿到核心 API。
// 注意 EntryPoint.h 会被一并包含，因此客户端必须自行实现 Petalume::CreateApplication()。

// For use by Petalume applications

#include "Petalume/Application.h"
#include "Petalume/Layer.h"
#include "Petalume/Log.h"

#include "Petalume/Input.h"
#include "Petalume/KeyCodes.h"
#include "Petalume/MouseButtonCodes.h"

#include "Petalume/ImGui/ImGuiLayer.h"

// ---Entry Point---------------------
// 放在最后包含：main() 需要用到上面这些类型，保证客户端替换入口时依赖已就绪
#include "Petalume/EntryPoint.h"
// -----------------------------------