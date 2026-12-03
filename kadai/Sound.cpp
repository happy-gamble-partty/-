#include "Sound.h"
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")



//デストラクタ
Sound::~Sound()
{
    Stop();
}

//音楽再生
bool Sound::Play(const wchar_t* filePath, bool loop)
{
    //現在の音楽を停止
    Stop();

    DWORD flags = SND_FILENAME
        | SND_ASYNC
        | SND_NODEFAULT;

    //ループ再生する場合
    if (loop)
    {
        flags |= SND_LOOP;
    }

    return PlaySoundW(filePath, nullptr, flags) != FALSE;
}

//音楽停止
void Sound::Stop()
{
    PlaySoundW(nullptr, nullptr, 0);
}
