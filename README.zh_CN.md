[English](README.md) | 简体中文

# scroll

[![C++](https://img.shields.io/badge/C%2B%2B-00599C?logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Windows](https://img.shields.io/badge/Windows-10%2B-0078D4?logo=windows&logoColor=white)](https://www.microsoft.com/windows)
[![UI Automation](https://img.shields.io/badge/UI%20Automation-Win32-5C2D91?logo=windows&logoColor=white)](https://learn.microsoft.com/windows/win32/winauto/entry-uiauto-win32)

一个纯 Windows 的控制台小工具：通过 UI Automation 探测鼠标光标下的窗口，并可驱动该窗口滚动，是通向滚动（长页面）截图的一次实验。

## 功能

- **光标跟踪**：每秒轮询一次光标位置，位置一旦变化就重新探测其下的窗口。
- **精确窗口边框**：打印窗口标题、光标坐标与窗口边界；边界使用 `DwmGetWindowAttribute(DWMWA_EXTENDED_FRAME_BOUNDS)` 获取而非 `GetWindowRect`，从而排除不可见的调整边框。
- **UI 元素枚举**：将 HWND 转换为 `IUIAutomationElement`，递归遍历控件视图，打印每个元素的控件类型与包围矩形。
- **滚动驱动**：`ScrollWindowDown()` 获取 UIA 的 `ScrollPattern`，以大增量滚动直到纵向滚动百分比达到 100%，并逐步（间隔 500 ms）输出进度。
- **辅助原型**：`DrawRedFrame()` 用 GDI 在窗口上绘制 3 px 红色边框；控制台代码页可在 GBK 与 UTF-8 之间切换。二者目前在 `main()` 中处于注释停用状态。

## 构建

- Visual Studio 2022（工具集 `v143`）、Windows SDK 10。
- 打开 `scroll.sln`，选择 `Debug`/`Release` 与 `x64`/`x86` 后编译，生成控制台程序 `scroll.exe`，链接 `dwmapi.lib`。

在控制台中运行，将鼠标移动到不同窗口上，即可看到该窗口的标题、光标位置、窗口矩形以及 UI 元素树。

## 相关链接

- GitHub：https://github.com/SunnyCapturer/scroll
- 窗口高亮配套项目：https://github.com/SunnyCapturer/WindowRect
