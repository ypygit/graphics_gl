// Graph3D.cpp : 定义应用程序的入口点。
//

#include "framework.h"
#include "Graph3D.h"
#include "Canvas.h"

#define MAX_LOADSTRING 100

// ============================================================
// 全局变量
// ============================================================
HINSTANCE hInst;                                // 当前实例
WCHAR szTitle[MAX_LOADSTRING];                  // 标题栏文本
WCHAR szWindowClass[MAX_LOADSTRING];            // 主窗口类名

// 窗口状态（无边框窗口使用固定坐标与尺寸）
HWND g_hWnd{};
int  g_wndX{ 300 };
int  g_wndY{ 100 };
int  g_wndW{ 800 };
int  g_wndH{ 600 };

// 双缓冲绘制资源
HDC     g_hdcScreen{};   // 窗口设备上下文
HDC     g_hdcMem{};      // 内存设备上下文（离屏缓冲）
HBITMAP g_hbmFrame{};    // DIB 位图句柄
void*   g_pFrameBits{};  // 指向 DIB 像素数据的指针

ns_gl::Canvas *g_pCanvas{nullptr};

// ============================================================
// 函数声明
// ============================================================
ATOM    MyRegisterClass(HINSTANCE hInstance);
BOOL    InitInstance(HINSTANCE, int);
BOOL    InitRenderer(HWND);
VOID    ShutdownRenderer();
VOID    RenderFrame();
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK About(HWND, UINT, WPARAM, LPARAM);

// ============================================================
// 应用程序入口
// ============================================================
int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // 初始化全局字符串
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_GRAPH3D, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // 执行应用程序初始化:
    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_GRAPH3D));

    MSG msg;

    // 主消息循环: PeekMessage 无消息时也返回，保证动画持续刷新
    while (true)
    {
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)   // 收到退出消息才结束循环
                break;

            if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        else
        {
            RenderFrame();   // 没有消息时也要画下一帧
        }
    }

    ShutdownRenderer();
    return (int)msg.wParam;
}

//
//  函数: MyRegisterClass()
//
//  目标: 注册窗口类。
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_GRAPH3D));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = nullptr;//MAKEINTRESOURCEW(IDC_GRAPH3D);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   函数: InitInstance(HINSTANCE, int)
//
//   目标: 保存实例句柄、创建主窗口并初始化渲染资源
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // 将实例句柄存储在全局变量中

   g_hWnd = CreateWindowW(szWindowClass, szTitle, WS_POPUP,
      g_wndX, g_wndY, g_wndW, g_wndH, nullptr, nullptr, hInstance, nullptr);

   if (!g_hWnd)
   {
      return FALSE;
   }

   if (!InitRenderer(g_hWnd))
   {
      DestroyWindow(g_hWnd);
      return FALSE;
   }

   ShowWindow(g_hWnd, nCmdShow);
   UpdateWindow(g_hWnd);

   return TRUE;
}

//
//  函数: InitRenderer(HWND)
//
//  目标: 创建 32 位 DIB 双缓冲，供逐帧绘制使用
//
BOOL InitRenderer(HWND hWnd)
{
    g_hdcScreen = GetDC(hWnd);
    if (!g_hdcScreen) return FALSE;

    g_hdcMem = CreateCompatibleDC(g_hdcScreen);
    if (!g_hdcMem) return FALSE;

    BITMAPINFO bmpInfo{};
    bmpInfo.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    bmpInfo.bmiHeader.biWidth       = g_wndW;
    bmpInfo.bmiHeader.biHeight      = g_wndH;
    bmpInfo.bmiHeader.biPlanes      = 1;
    bmpInfo.bmiHeader.biBitCount    = 32;
    bmpInfo.bmiHeader.biCompression = BI_RGB;

    g_hbmFrame = CreateDIBSection(g_hdcScreen, &bmpInfo, DIB_RGB_COLORS,
                                  &g_pFrameBits, nullptr, 0);
    if (!g_hbmFrame) return FALSE;

    SelectObject(g_hdcMem, g_hbmFrame);

    g_pCanvas = new ns_gl::Canvas(g_wndW, g_wndH, static_cast<ns_gl::RGBA*>(g_pFrameBits));
    if (!g_pCanvas) return FALSE;

    g_pCanvas->clear();

    return TRUE;
}

//
//  函数: ShutdownRenderer()
//
//  目标: 释放渲染资源
//
VOID ShutdownRenderer()
{
    if (g_hbmFrame)  { DeleteObject(g_hbmFrame);  g_hbmFrame = nullptr; }
    if (g_hdcMem)    { DeleteDC(g_hdcMem);        g_hdcMem = nullptr; }
    if (g_hdcScreen && g_hWnd)
    {
        ReleaseDC(g_hWnd, g_hdcScreen);
        g_hdcScreen = nullptr;
    }
}

//
//  函数: RenderFrame()
//
//  目标: 绘制一帧并呈现到屏幕
//  说明: 具体图形算法直接写 g_pFrameBits，最后统一 BitBlt 到屏幕
//
VOID RenderFrame()
{
    g_pCanvas->clear();

    // 橙色实心方块：从 (200,100) 到 (400,300)，逐点填充
    ns_gl::RGBA rgba(255, 112, 0);   // RGBA 构造参数是 (r, g, b, a) → 橙色
    for (int y = 100; y < 300; ++y)
        for (int x = 200; x < 400; ++x)
            g_pCanvas->drawPoint(x, y, rgba);

    g_pCanvas->drawLine(ns_gl::iVec2(300, 310), ns_gl::iVec2(550, 520), rgba);
    g_pCanvas->drawLine(550, 540, 300, 330, rgba);

    BitBlt(g_hdcScreen, 0, 0, g_wndW, g_wndH,
           g_hdcMem, 0, 0, SRCCOPY);
}

//
//  函数: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  目标: 处理主窗口的消息。
//
//  WM_COMMAND   - 处理应用程序菜单
//  WM_PAINT     - 绘制主窗口
//  WM_NCHITTEST - 无边框窗口的拖动支持
//  WM_KEYDOWN   - 键盘快捷键（Esc 退出）
//  WM_DESTROY   - 发送退出消息并返回
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // 分析菜单选择:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            BeginPaint(hWnd, &ps);
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_NCHITTEST:
        // 无边框窗口没有标题栏：把整个客户区当作标题栏，支持鼠标拖动
        return HTCAPTION;
    case WM_KEYDOWN:
        // Esc 退出程序
        if (wParam == VK_ESCAPE)
            DestroyWindow(hWnd);
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// “关于”框的消息处理程序。
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}