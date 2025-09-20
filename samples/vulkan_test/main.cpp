#include "vulkan_triangle_test.h"
#include <iostream>
#include <chrono>
#include <thread>

#ifdef _WIN32
#include <windows.h>

// Windows消息处理
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    VulkanTriangleTest* test = reinterpret_cast<VulkanTriangleTest*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));

    switch (uMsg)
    {
    case WM_SIZE:
        if (test && wParam != SIZE_MINIMIZED)
        {
            UINT width = LOWORD(lParam);
            UINT height = HIWORD(lParam);
            test->resize(width, height);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}

bool CreateTestWindow(HWND& hwnd, HINSTANCE& hInstance, const std::string& title, int width, int height)
{
    hInstance = GetModuleHandle(nullptr);

    WNDCLASSEX wc = {};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "VulkanTestWindow";

    if (!RegisterClassEx(&wc))
    {
        std::cerr << "Failed to register window class!" << std::endl;
        return false;
    }

    RECT rect = { 0, 0, width, height };
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

    hwnd = CreateWindowEx(
        0,
        "VulkanTestWindow",
        title.c_str(),
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        rect.right - rect.left, rect.bottom - rect.top,
        nullptr, nullptr, hInstance, nullptr
    );

    if (!hwnd)
    {
        std::cerr << "Failed to create window!" << std::endl;
        return false;
    }

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    return true;
}

int main()
{
    std::cout << "Starting Vulkan Triangle Test..." << std::endl;

    const int WINDOW_WIDTH = 800;
    const int WINDOW_HEIGHT = 600;

    HWND hwnd;
    HINSTANCE hInstance;

    // 创建窗口
    if (!CreateTestWindow(hwnd, hInstance, "Vulkan Triangle Test", WINDOW_WIDTH, WINDOW_HEIGHT))
    {
        std::cerr << "Failed to create test window!" << std::endl;
        return -1;
    }

    // 创建Vulkan测试实例
    VulkanTriangleTest test;

    // 将测试实例与窗口关联
    SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&test));

    // 初始化Vulkan
    if (!test.initialize(hwnd, WINDOW_WIDTH, WINDOW_HEIGHT))
    {
        std::cerr << "Failed to initialize Vulkan test!" << std::endl;
        DestroyWindow(hwnd);
        return -1;
    }

    std::cout << "Vulkan Triangle Test initialized successfully!" << std::endl;
    std::cout << "Starting render loop..." << std::endl;

    // 主循环
    MSG msg = {};
    bool running = true;
    auto lastTime = std::chrono::high_resolution_clock::now();
    int frameCount = 0;

    while (running)
    {
        // 处理Windows消息
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                running = false;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        if (running)
        {
            // 渲染三角形
            test.render();

            // 简单的FPS计算
            frameCount++;
            auto currentTime = std::chrono::high_resolution_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastTime);

            if (elapsed.count() >= 1)
            {
                std::cout << "FPS: " << frameCount << std::endl;
                frameCount = 0;
                lastTime = currentTime;
            }

            // 控制帧率
            std::this_thread::sleep_for(std::chrono::milliseconds(16)); // ~60 FPS
        }
    }

    std::cout << "Shutting down..." << std::endl;

    // 清理
    test.cleanup();
    DestroyWindow(hwnd);
    UnregisterClass("VulkanTestWindow", hInstance);

    std::cout << "Vulkan Triangle Test completed successfully!" << std::endl;
    return 0;
}

#else
// 非Windows平台的实现
int main()
{
    std::cerr << "This test is currently only implemented for Windows platform!" << std::endl;
    return -1;
}
#endif