#include "Game.h"
#include <windowsx.h>
#include <stdio.h>



// 画像やボタンの座標
namespace
{
    constexpr RECT TITLE_IMAGE =     { 240, 50, 560, 300  };
    constexpr RECT MONSTER_IMAGE =   { 240, 85, 560, 405  };
    constexpr RECT NEW_BUTTON =      { 300, 320, 500, 365 };
    constexpr RECT CONTINUE_BUTTON = { 300, 380, 500, 425 };
    constexpr RECT EXIT_BUTTON =     { 300, 440, 500, 485 };
    constexpr RECT TITLE_BUTTON =    { 300, 500, 500, 545 };
}

// デストラクタ
Game::~Game()
{
    if (hwnd != nullptr)
    {
        DestroyWindow(hwnd);
    }
}

// ゲーム初期化
bool Game::Initialize(HINSTANCE hInstance, int nCmdShow)
{
    WNDCLASSW wc = {};

    wc.lpfnWndProc = Game::WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"MonsterFactoryWindow";
    wc.hCursor = LoadCursorW(
        nullptr,
        MAKEINTRESOURCEW(32512)
    );
    wc.hbrBackground = GetSysColorBrush(COLOR_WINDOW);

    if (!RegisterClassW(&wc))
    {
        return false;
    }

    DWORD style = WS_OVERLAPPED
        | WS_CAPTION
        | WS_SYSMENU
        | WS_MINIMIZEBOX;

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

    if (hwnd == nullptr)
    {
        return false;
    }

    // セーブデータによって初期画面を変更
    if (HasSaveData())
    {
        ChangeScene(Scene::Title);
    }
    else
    {
        ChangeScene(Scene::Egg);
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    return true;
}

// メッセージループ
int Game::Run()
{
    MSG msg = {};
    BOOL result;

    while ((result = GetMessageW(&msg, nullptr, 0, 0)) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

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

// ウィンドウメッセージの受付
LRESULT CALLBACK Game::WndProc(
    HWND window,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam
)
{
    Game* game = nullptr;

    if (msg == WM_NCCREATE)
    {
        CREATESTRUCTW* cs =
            reinterpret_cast<CREATESTRUCTW*>(lParam);

        game = static_cast<Game*>(cs->lpCreateParams);

        if (game == nullptr)
        {
            return FALSE;
        }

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
        game = reinterpret_cast<Game*>(
            GetWindowLongPtrW(window, GWLP_USERDATA)
            );
    }

    if (game != nullptr)
    {
        LRESULT result = game->HandleMessage(
            window, msg, wParam, lParam
        );

        if (msg == WM_NCDESTROY)
        {
            SetWindowLongPtrW(window, GWLP_USERDATA, 0);
            game->hwnd = nullptr;
        }

        return result;
    }

    return DefWindowProcW(window, msg, wParam, lParam);
}

// メッセージ処理
LRESULT Game::HandleMessage(
    HWND window,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam
)
{
    switch (msg)
    {
    case WM_PAINT:
    {
        PAINTSTRUCT ps = {};
        HDC hdc = BeginPaint(window, &ps);

        Draw(hdc);

        EndPaint(window, &ps);
        return 0;
    }

    case WM_KEYDOWN:
    {
        OnKeyDown(wParam);
        return 0;
    }

    case WM_DESTROY:
    {
        sound.Stop();
        PostQuitMessage(0);
        return 0;
    }
    }

    return DefWindowProcW(window, msg, wParam, lParam);
}

// 画面切り替え
void Game::ChangeScene(Scene nextScene)
{
    // 同じ画面なら何もしない
    if (currentScene == nextScene)
    {
        return;
    }

    currentScene = nextScene;
    bool played = true;

    // 画面に対応する音楽を再生
    switch (currentScene)
    {
    case Scene::Title:
        played = sound.Play(
            L"Assets/BGM/title.wav", true
        );
        break;

    case Scene::Egg:
        played = sound.Play(
            L"Assets/BGM/egg.wav", true
        );
        break;

    case Scene::Training:
        played = sound.Play(
            L"Assets/BGM/training.wav", true
        );
        break;

    case Scene::GameOver:
        played = sound.Play(
            L"Assets/BGM/gameover.wav", false
        );
        break;

    default:
        sound.Stop();
        break;
    }

    // 音楽の再生に失敗した場合
    if (!played)
    {
        OutputDebugStringW(L"BGM playback failed.\n");
    }

    // 画面の再描画を要求
    InvalidateRect(hwnd, nullptr, TRUE);
}

// セーブデータの存在確認
bool Game::HasSaveData() const
{
    DWORD attributes = GetFileAttributesW(L"save.dat");

    return attributes != INVALID_FILE_ATTRIBUTES
        && (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

// ゲーム画面の描画
void Game::Draw(HDC hdc)
{
    const wchar_t* text = L"";

    switch (currentScene)
    {
    case Scene::Title:
        text = L"Title Scene";
        break;

    case Scene::Egg:
        text = L"Egg Scene";
        break;

    case Scene::Training:
        text = L"Training Scene";
        break;

    case Scene::GameOver:
        text = L"Game Over Scene";
        break;

    default:
        break;
    }

    TextOutW(
        hdc,
        30,
        30,
        text,
        lstrlenW(text)
    );
}

// BMP画像の読み込み
HBITMAP Game::LoadBmp(const wchar_t* filePath)
{
    HBITMAP bitmap = static_cast<HBITMAP>(
        LoadImageW(
            nullptr,
            filePath,
            IMAGE_BITMAP,
            0,
            0,
            LR_LOADFROMFILE | LR_CREATEDIBSECTION
        )
        );

    if (bitmap == nullptr)
    {
        OutputDebugStringW(L"BMP load failed: ");
        OutputDebugStringW(filePath);
        OutputDebugStringW(L"\n");
    }

    return bitmap;
}
// ゲームで使用する画像の読み込み
void Game::LoadImages()
{
    titleBmp = LoadBmp(L"Assets/Images/title.bmp");
    eggBmp = LoadBmp(L"Assets/Images/egg.bmp");
    babyBmp = LoadBmp(L"Assets/Images/baby.bmp");
    gameOverBmp = LoadBmp(L"Assets/Images/gameover.bmp");
}