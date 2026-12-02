
#include "Game.h"

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow
)
{
    // Gameオブジェクトの生成
    Game game;

    // 初期化
    if (!game.Initialize(hInstance, nCmdShow))
    {
        MessageBoxW(
            nullptr,
            L"Game initialization failed.",
            L"Error",
            MB_OK | MB_ICONERROR
        );

        return 1;
    }

    // ゲーム開始
    return game.Run();
}
