#pragma once

// 鼠标按键常量表：数值直接对应 GLFW 的按键编号，命名统一为 PL_MOUSE_BUTTON_ 前缀。
// 0/1/2 依次是左键、右键、中键（与常见的 左/中/右 顺序不同，使用时注意）。

//From glfw.h
#define PL_MOUSE_BUTTON_1         0
#define PL_MOUSE_BUTTON_2         1
#define PL_MOUSE_BUTTON_3         2
#define PL_MOUSE_BUTTON_4         3
#define PL_MOUSE_BUTTON_5         4
#define PL_MOUSE_BUTTON_6         5
#define PL_MOUSE_BUTTON_7         6
#define PL_MOUSE_BUTTON_8         7
#define PL_MOUSE_BUTTON_LAST      PL_MOUSE_BUTTON_8
#define PL_MOUSE_BUTTON_LEFT      PL_MOUSE_BUTTON_1
#define PL_MOUSE_BUTTON_RIGHT     PL_MOUSE_BUTTON_2
#define PL_MOUSE_BUTTON_MIDDLE    PL_MOUSE_BUTTON_3