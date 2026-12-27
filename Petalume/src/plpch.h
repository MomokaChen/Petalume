#pragma once

// 预编译头（PCH）：集中引入引擎各处的常用标准库与平台头文件，避免每个 .cpp 重复解析。
// 新增源文件时应默认包含它，公共依赖优先加在这里而不是零散地写 #include。

#include <iostream>
#include <memory>
#include <utility>
#include <algorithm>
#include <functional>

#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <unordered_set>

#include "Petalume/Log.h"

// Windows.h 会污染大量全局宏（如 min/max），放到最后包含可减少对其他头文件的影响
#ifdef PL_PLATFORM_WINDOWS
#include <Windows.h>
#endif