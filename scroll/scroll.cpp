// scroll.cpp : This file contains the 'main' function. Program execution begins and ends there.
//


#include <windows.h>          #include <windows.h>           // Windows API 必需的头文件
#include <iostream>
#include <fstream>
#include <string>
#include <oleacc.h>            // 用于 UI Automation
#include <UIAutomationCore.h>  // UI Automation 核心
#include <UIAutomation.h>      // UI Automation 顶层头文件

// 你的代码...


// 检查窗口是否滚动到底部
bool IsScrolledToBottomWithUIAutomation(HWND hWnd) {
    IUIAutomation* automation = nullptr;
    IUIAutomationElement* rootElement = nullptr;
    IUIAutomationScrollPattern* scrollPattern = nullptr;

    // 初始化 UI Automation
    if (FAILED(CoInitializeEx(NULL, COINIT_MULTITHREADED))) {
        return false;
    }

    HRESULT hr = CoCreateInstance(CLSID_CUIAutomation, NULL, CLSCTX_INPROC_SERVER, IID_IUIAutomation, (void**)&automation);
    if (FAILED(hr) || !automation) {
        CoUninitialize();
        return false;
    }

    // 从窗口句柄获取 UI Automation 元素
    hr = automation->ElementFromHandle(hWnd, &rootElement);
    if (FAILED(hr) || !rootElement) {
        automation->Release();
        CoUninitialize();
        return false;
    }

    // 查找滚动模式（ScrollPattern）
    hr = rootElement->GetCurrentPatternAs(UIA_ScrollPatternId, IID_PPV_ARGS(&scrollPattern));
    if (SUCCEEDED(hr) && scrollPattern) {
        double verticalPercent = 0;
        scrollPattern->get_CurrentVerticalScrollPercent(&verticalPercent);

        // 判断滚动条是否已经到达底部
        if (verticalPercent >= 100.0) {  // 100% 表示已经到达底部
            scrollPattern->Release();
            rootElement->Release();
            automation->Release();
            CoUninitialize();
            return true;
        }

        scrollPattern->Release();
    }

    rootElement->Release();
    automation->Release();
    CoUninitialize();
    return false;
}

void SimulateMouseWheelDown(HWND hWnd) {
    // 滚动量，正值表示向上滚动，负值表示向下滚动
    int wheel = 120;

    // 创建一个MOUSEEVENTF_WHEEL事件的参数
    INPUT input = { 0 };
    input.type = INPUT_MOUSE;
    input.mi.dx = 0; // X位置
    input.mi.dy = 0; // Y位置
    input.mi.mouseData = wheel * -1; // 向下滚动
    input.mi.dwFlags = MOUSEEVENTF_WHEEL;
    input.mi.time = 0;
    input.mi.dwExtraInfo = 0;

    // 发送事件
    SendInput(1, &input, sizeof(INPUT));
}

int main()
{
    HWND hwnd = (HWND)0x00090A3E6; // notepad++ 0x00030F3C    chrome-0x00090A3E6;  // Replace with the correct handle
    //if (!IsWindow(hwnd)) {
    //    std::cerr << "Invalid window handle!" << std::endl;
    //    return 1;
    //}

    while (true) {
        SimulateMouseWheelDown(hwnd);
         //SendMessage(hwnd, WM_VSCROLL, SB_PAGEDOWN, 0);
        Sleep(100); // Wait for the scroll to complete

        // 检查是否滚动到底部
        if (IsScrolledToBottomWithUIAutomation(hwnd)) {
            std::wcout << L"Scroll Complete to bottom.";
            break; // 退出循环
        }
    }

    std::cout << "Hello World!\n";
}
