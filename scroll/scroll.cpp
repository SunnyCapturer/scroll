#include <UIAutomation.h>
#include <windows.h>
#include <iostream>
#include <dwmapi.h>

#pragma comment(lib, "dwmapi.lib")

// 初始化 UI Automation
IUIAutomation* InitializeUIAutomation() {
    IUIAutomation* automation = nullptr;
    HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
    if (FAILED(hr)) {
        std::wcout << L"初始化 COM 失败。" << std::endl;
        return nullptr;
    }
    hr = CoCreateInstance(CLSID_CUIAutomation, NULL, CLSCTX_INPROC_SERVER, IID_IUIAutomation, (void**)&automation);
    if (FAILED(hr) || !automation) {
        std::wcout << L"创建 UIAutomation 实例失败。" << std::endl;
        CoUninitialize();
        return nullptr;
    }
    return automation;
}

// 获取窗口标题栏内容
std::wstring GetWindowTitle(HWND hWnd) {
    const int maxTitleLength = 256;
    wchar_t title[maxTitleLength];
    GetWindowTextW(hWnd, title, maxTitleLength);
    return std::wstring(title);
}

// 绘制红色边框
void DrawRedFrame(HWND hwnd, RECT rect) {
    HDC hdc = GetWindowDC(hwnd);  // 获取窗口设备上下文
    if (hdc) {
        // 设置红色笔刷
        HPEN redPen = CreatePen(PS_SOLID, 3, RGB(255, 0, 0));
        HPEN oldPen = (HPEN)SelectObject(hdc, redPen);

        // 绘制矩形边框
        Rectangle(hdc, rect.left, rect.top, rect.right, rect.bottom);

        // 恢复原始的笔刷
        SelectObject(hdc, oldPen);
        DeleteObject(redPen);

        ReleaseDC(hwnd, hdc);  // 释放设备上下文
    }
}

// 打印当前窗口的详细信息（包括标题和光标位置）
void PrintWindowDetails(HWND hWnd, POINT cursorPos) {
    if (!hWnd) return;




    // 获取窗口标题
    std::wstring windowTitle = GetWindowTitle(hWnd);
    std::wcout << L"窗口标题: " << windowTitle << std::endl;

    // 打印当前光标位置
    std::wcout << L"当前光标位置: (" << cursorPos.x << L", " << cursorPos.y << L")" << std::endl;


    // 获取窗口边界矩形
    RECT rect;
    //GetWindowRect(hWnd, &rect);
    DwmGetWindowAttribute(hWnd, DWMWA_EXTENDED_FRAME_BOUNDS, &rect, sizeof(RECT));
    // 打印详细信息：控件类型和边界矩形
    std::wcout << L"rect 边界矩形: (" << rect.left << L", "
        << rect.top << L", " << rect.right - rect.left << L" * "
        << rect.bottom - rect.top << L")" << std::endl;
    
}

// 打印元素的详细信息
void PrintElementDetails(IUIAutomationElement* element) {
    if (!element) return;

    // 获取控件类型
    CONTROLTYPEID controlType;
    element->get_CurrentControlType(&controlType);

    // 获取控件的边界矩形
    RECT boundingRect;
    element->get_CurrentBoundingRectangle(&boundingRect);

    // 打印详细信息：控件类型和边界矩形
    std::wcout << L"控件类型: " << controlType
        << L", 边界矩形: (" << boundingRect.left << L", "
        << boundingRect.top << L", " << boundingRect.right - boundingRect.left << L" * "
        << boundingRect.bottom - boundingRect.top << L")" << std::endl;
}

// 递归打印元素的子元素
void PrintChildElements(IUIAutomation* automation, IUIAutomationElement* element) {
    if (!automation || !element) return;

    // 创建树遍历器
    IUIAutomationTreeWalker* treeWalker = nullptr;
    automation->get_ControlViewWalker(&treeWalker);

    if (treeWalker) {
        IUIAutomationElement* child = nullptr;
        treeWalker->GetFirstChildElement(element, &child);
        while (child) {
            PrintElementDetails(child);

            // 递归打印当前子元素的子元素
            PrintChildElements(automation, child);

            IUIAutomationElement* next = nullptr;
            treeWalker->GetNextSiblingElement(child, &next);
            child->Release();
            child = next;
        }
        treeWalker->Release();
    }
}

// 窗口向下滚动的功能
bool ScrollWindowDown(IUIAutomationElement* rootElement) {
    if (!rootElement) return false;

    IUIAutomationScrollPattern* scrollPattern = nullptr;
    HRESULT hr = rootElement->GetCurrentPatternAs(UIA_ScrollPatternId, IID_PPV_ARGS(&scrollPattern));

    if (SUCCEEDED(hr) && scrollPattern) {
        double verticalPercent = 0;
        scrollPattern->get_CurrentVerticalScrollPercent(&verticalPercent);

        while (verticalPercent < 100.0) {
            scrollPattern->Scroll(ScrollAmount_LargeIncrement, ScrollAmount_NoAmount);
            scrollPattern->get_CurrentVerticalScrollPercent(&verticalPercent);
            std::wcout << L"向下滚动, 当前滚动百分比: " << verticalPercent << L"%" << std::endl;

            if (verticalPercent >= 100.0) {
                std::wcout << L"到达窗口底部。" << std::endl;
                scrollPattern->Release();
                return true;
            }

            Sleep(500);  // 在滚动之间加入延迟
        }

        scrollPattern->Release();
    }

    return false;
}

#include <cwctype>  // for iswdigit
using namespace std;

int main() {

    SetConsoleCP(936);
    SetConsoleCP(936);
    //SetConsoleOutputCP(437);                           // 设置终端输出代码页为 UTF-8， 这两行不推荐开启
    //SetConsoleCP(CP_UTF8);
    //SetConsoleOutputCP(CP_UTF8);                           // 设置终端输出代码页为 UTF-8， 这两行不推荐开启

    wcin.imbue(locale(locale(), "", LC_CTYPE));    // 解决 wcin 在终端上输入中文，实际按照 GBK 编码录入
    wcout.imbue(locale(locale(), "", LC_CTYPE));   // 解决 wcout 输出不显示中文； 或替换为 wcout.imbue(locale("chs"));

    const UINT consoleCP = GetConsoleCP();
    const UINT consoleOutputCP = GetConsoleOutputCP();
    wcout << L"Console Input Code Page(代码页): " << consoleCP << endl;
    wcout << L"Console Output Code Page(代码页): " << consoleOutputCP << endl << endl;



    // 步骤 1：初始化 UI Automation
    IUIAutomation* automation = InitializeUIAutomation();
    if (!automation) {
        return -1;
    }

    POINT prevCursorPos = { 0 };  // 存储先前的光标位置

    while (true) {
        // 步骤 2：获取当前光标位置
        POINT cursorPos;
        GetCursorPos(&cursorPos);

        // 检查光标位置是否改变
        if (cursorPos.x != prevCursorPos.x || cursorPos.y != prevCursorPos.y) {
            prevCursorPos = cursorPos;  // 更新存储的位置

            std::wcout << L"-------------------------------------" << std::endl;

            // 步骤 3：从光标位置获取窗口句柄
            HWND hWnd = WindowFromPoint(cursorPos);
            if (!hWnd) {
                std::wcout << L"无法从光标位置获取窗口。" << std::endl;
                continue;
            }

            // 步骤 4：打印当前窗口标题和光标位置
            PrintWindowDetails(hWnd, cursorPos);

            // 步骤 5：从窗口句柄获取根元素
            IUIAutomationElement* rootElement = nullptr;
            HRESULT hr = automation->ElementFromHandle(hWnd, &rootElement);
            if (FAILED(hr) || !rootElement) {
                std::wcout << L"无法从窗口句柄获取 UI 元素。" << std::endl;
                continue;
            }

            // 步骤 6：打印窗口的子元素（类型和大小）
            std::wcout << L"打印窗口 (" << cursorPos.x << L", " << cursorPos.y << L") 的子元素:" << std::endl;
            PrintChildElements(automation, rootElement);

            

            // 步骤 7：绘制红框
            //DrawRedFrame(hWnd, rect);

            // 步骤 8：尝试向下滚动窗口
            //std::wcout << L"尝试向下滚动窗口..." << std::endl;
            //if (!ScrollWindowDown(rootElement)) {
            //    std::wcout << L"滚动失败或不支持滚动。" << std::endl;
            //}

            // 清理
            rootElement->Release();
        }

        Sleep(1000);  // 小延迟，减少 CPU 使用率
    }

    automation->Release();
    CoUninitialize();
    return 0;
}
