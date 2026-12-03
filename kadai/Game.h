
#pragma once

#include <windows.h>
#include "Sound.h"

// ゲーム画面の種類
enum class Scene
{
    None,
    Title,
    Egg,
    Training,
    GameOver
};

class Game
{
public:
    Game() = default;
    ~Game();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    bool Initialize(HINSTANCE hInstance, int nCmdShow);
    int Run();

private:
    HWND hwnd = nullptr;

    static constexpr int SCREEN_WIDTH = 800;
    static constexpr int SCREEN_HEIGHT = 600;

    // 現在の画面
    Scene currentScene = Scene::None;

    // 音楽管理
    Sound sound;

    // BMP画像
    HBITMAP titleBmp = nullptr;
    HBITMAP eggBmp = nullptr;
    HBITMAP babyBmp = nullptr;
    HBITMAP gameOverBmp = nullptr;

    // 孵化に必要なクリック回数
    static constexpr int HATCH_CLICKS = 20;

    // 現在のクリック回数
    int eggClickCount = 0;

    // 画像管理
    HBITMAP LoadBmp(const wchar_t* filePath);
    void LoadImages();
    void ReleaseImages();

    // BMP描画
    bool DrawBmp(
        HDC hdc,
        HBITMAP bitmap,
        const RECT& rect
    );

    // UI描画
    void DrawButton(
        HDC hdc,
        RECT rect,
        const wchar_t* text
    );

    void DrawLabel(
        HDC hdc,
        RECT rect,
        const wchar_t* text
    );

    // クリック処理
    void OnClick(int x, int y);

    // 当たり判定
    bool IsHit(const RECT& rect, int x, int y) const;

    // 画面管理
    void ChangeScene(Scene nextScene);
    bool HasSaveData() const;

    // 描画処理
    void Draw(HDC hdc);

    // キーボード入力
    void OnKeyDown(WPARAM key);

    static LRESULT CALLBACK WndProc(
        HWND window,
        UINT msg,
        WPARAM wParam,
        LPARAM lParam
    );

    LRESULT HandleMessage(
        HWND window,
        UINT msg,
        WPARAM wParam,
        LPARAM lParam
    );
};
