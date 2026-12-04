#pragma once
#include <Windows.h>
#include <mmsystem.h>
#pragma comment( lib, "winmm.lib" )

//---------------------------------------
// サウンドクラス.
//---------------------------------------
class CSound
{
public:
    static const int STR_BUFFER_MAX = 256;

    CSound();
    ~CSound();
    CSound(const CSound&) = delete;
    CSound& operator=(const CSound&) = delete;

    bool Open(const char* sFileName, const char* sAlias, HWND hWnd);
    bool Close();
    bool Play(bool bNotify = false);
    bool PlayLoop();
    bool PlaySE();
    bool Stop();
    bool GetStatus(char* sStatus);
    bool IsStopped();
    bool SeekToStart();

private:
    HWND m_hWnd;
    char m_sAlias[STR_BUFFER_MAX];
    bool m_bOpened;
};
