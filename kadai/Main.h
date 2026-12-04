#pragma once
#include <Windows.h>
#include "Global.h"

#define APP_NAME  "MonsterFactory"
#define WND_TITLE "Monster Factory"

LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg,
    WPARAM wParam, LPARAM lParam);
