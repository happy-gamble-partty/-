
#include "Game.h"

//デストラクタ
Game::~Game()
{
    //ウィンドウが残っている場合は破棄する
    if (hwnd != nullptr)
    {
        DestroyWindow(hwnd);
    }
}

//ゲームの初期化
bool Game::Initialize(HINSTANCE hInstance, int nCmdShow)
{
    //ウィンドウクラスの設定
    WNDCLASSW wc = {};

    wc.lpfnWndProc = Game::WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"MonsterFactoryWindow";
    wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    wc.hbrBackground = GetSysColorBrush(COLOR_WINDOW);

    //ウィンドウクラスを登録する
    if (!RegisterClassW(&wc))
    {
        return false;
    }

    //サイズ変更できないウィンドウにする
    DWORD style = WS_OVERLAPPED
        | WS_CAPTION
        | WS_SYSMENU
        | WS_MINIMIZEBOX;

    //描画領域が800×600になるように調整する
    RECT rect = {
        0,
        0,
        SCREEN_WIDTH,
        SCREEN_HEIGHT
    };

    if (!AdjustWindowRectEx(&rect, style, FALSE, 0))
    {
        return false;
    }

    //ウィンドウの作成
    hwnd = CreateWindowExW(
        0,
        wc.lpszClassName,
        L"Monster Factory",
        style,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        rect.right - rect.left,
        rect.bottom - rect.top,
        nullptr,
        nullptr,
        hInstance,
        this
    );

    //ウィンドウの生成に失敗した場合
    if (hwnd == nullptr)
    {
        return false;
    }

    //ウィンドウの表示
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    return true;
}

//メッセージループ
int Game::Run()
{
    MSG msg = {};
    BOOL result;

    while ((result = GetMessageW(&msg, nullptr, 0, 0)) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    //メッセージの取得に失敗した場合
    if (result == -1)
    {
        MessageBoxW(
            hwnd,
            L"Failed to get message.",
            L"Error",
            MB_OK | MB_ICONERROR
        );

        return 1;
    }

    return static_cast<int>(msg.wParam);
}

//Windowsからのメッセージを受け取る
LRESULT CALLBACK Game::WndProc(
    HWND window,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam
)
{
    Game* game = nullptr;

    //ウィンドウ作成時
    if (msg == WM_NCCREATE)
    {
        //ウィンドウ作成時の情報を取得
        CREATESTRUCTW* cs =
            reinterpret_cast<CREATESTRUCTW*>(lParam);

        //CreateWindowExWで渡したthisを取得
        game = static_cast<Game*>(cs->lpCreateParams);

        if (game == nullptr)
        {
            return FALSE;
        }

        //ウィンドウにGameオブジェクトを登録
        SetLastError(ERROR_SUCCESS);

        if (SetWindowLongPtrW(
            window,
            GWLP_USERDATA,
            reinterpret_cast<LONG_PTR>(game)
        ) == 0 && GetLastError() != ERROR_SUCCESS)
        {
            return FALSE;
        }

        game->hwnd = window;
    }
    else
    {
        //登録されているGameオブジェクトを取得
        game = reinterpret_cast<Game*>(
            GetWindowLongPtrW(window, GWLP_USERDATA)
            );
    }

    //Gameオブジェクトが存在する場合
    if (game != nullptr)
    {
        LRESULT result = game->HandleMessage(
            window, msg, wParam, lParam
        );

        //ウィンドウが完全に破棄されるとき
        if (msg == WM_NCDESTROY)
        {
            SetWindowLongPtrW(window, GWLP_USERDATA, 0);
            game->hwnd = nullptr;
        }

        return result;
    }

    return DefWindowProcW(window, msg, wParam, lParam);
}

//実際のメッセージ処理
LRESULT Game::HandleMessage(
    HWND window,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam
)
{
    switch (msg)
    {
        // 描画処理
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(window, &ps);

        Draw(hdc);

        EndPaint(window, &ps);

        return 0;
    }

    //ウィンドウ破棄
    case WM_DESTROY:
    {
        PostQuitMessage(0);

        return 0;
    }
    }

    return DefWindowProcW(window, msg, wParam, lParam);
}

//ゲーム画面の描画
void Game::Draw(HDC hdc)
{
    const wchar_t* text = L"Monster Factory";

    TextOutW(
        hdc,
        30,
        30,
        text,
        lstrlenW(text)
    );
}
