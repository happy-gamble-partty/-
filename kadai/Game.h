
#pragma once

#include <windows.h>

class Game
{
public:
    // コンストラクタ
    Game() = default;

    // デストラクタ
    ~Game();

    // コピーを禁止
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    // ゲームの初期化
    bool Initialize(HINSTANCE hInstance, int nCmdShow);

    // メッセージループ
    int Run();

private:
    // ウィンドウハンドル
    HWND hwnd = nullptr;

    // ゲーム画面のサイズ
    static constexpr int SCREEN_WIDTH = 800;
    static constexpr int SCREEN_HEIGHT = 600;

    // Windowsからのメッセージを受け取る
    static LRESULT CALLBACK WndProc(
        HWND window,
        UINT msg,
        WPARAM wParam,
        LPARAM lParam
    );

    // Gameオブジェクトでメッセージを処理する
    LRESULT HandleMessage(
        HWND window,
        UINT msg,
        WPARAM wParam,
        LPARAM lParam
    );

    // ゲーム画面の描画
    void Draw(HDC hdc);
};
