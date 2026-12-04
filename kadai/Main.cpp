#include "Main.h"
#include "Game.h"
#include <windowsx.h>

//ゲームクラスのインスタンス.
static Game g_Game;
static const UINT_PTR TIMER_ID = 1;

//ウィンドウ関数.
LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg,
    WPARAM wParam, LPARAM lParam)
{
    switch (uMsg) {
    case WM_CREATE:
        if (g_Game.Create(hWnd) == false) {
            g_Game.Destroy();
            return -1;
        }
        if (SetTimer(hWnd, TIMER_ID, 1000 / FPS, nullptr) == 0) {
            g_Game.Destroy();
            return -1;
        }
        return 0;

    case WM_TIMER:
        if (wParam == TIMER_ID) g_Game.Update();
        return 0;

    case WM_LBUTTONDOWN:
        g_Game.OnClick(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        return 0;

    case WM_PAINT:
    {
        PAINTSTRUCT ps = {};
        HDC hDC = BeginPaint(hWnd, &ps);
        if (g_Game.GetScreenDC() != nullptr) {
            //裏画面に全て描いてから画面へ転送する.
            g_Game.Draw();
            BitBlt(hDC, 0, 0, WND_W, WND_H,
                g_Game.GetScreenDC(), 0, 0, SRCCOPY);
        }
        EndPaint(hWnd, &ps);
        return 0;
    }

    case WM_ERASEBKGND:
        return 1;

    case WM_CLOSE:
        //タイトルからだけ通常終了できる.
        if (g_Game.IsTitle() == true) DestroyWindow(hWnd);
        return 0;

    case WM_DESTROY:
        KillTimer(hWnd, TIMER_ID);
        g_Game.Destroy();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hWnd, uMsg, wParam, lParam);
}

//メイン関数.
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
    PSTR lpCmdLine, int nCmdShow)
{
    WNDCLASSA wc = {};
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursorA(nullptr, MAKEINTRESOURCEA(32512));
    wc.lpszClassName = APP_NAME;

    if (RegisterClassA(&wc) == 0) {
        MessageBoxA(nullptr, "RegisterClass failed.", "Error", MB_OK);
        return 1;
    }

    DWORD dwStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT rect = { 0, 0, WND_W, WND_H };
    if (AdjustWindowRect(&rect, dwStyle, FALSE) == 0) return 1;

    HWND hWnd = CreateWindowA(APP_NAME, WND_TITLE, dwStyle,
        CW_USEDEFAULT, CW_USEDEFAULT,
        rect.right - rect.left, rect.bottom - rect.top,
        nullptr, nullptr, hInstance, nullptr);
    if (hWnd == nullptr) {
        MessageBoxA(nullptr, "CreateWindow failed.", "Error", MB_OK);
        return 1;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg = {};
    BOOL result;
    while ((result = GetMessageA(&msg, nullptr, 0, 0)) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    if (result == -1) {
        if (IsWindow(hWnd)) DestroyWindow(hWnd);
        return 1;
    }
    return (int)msg.wParam;
}
