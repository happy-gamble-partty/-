#pragma once



class Sound
{
public:
    ~Sound();

    //音楽を再生する
    bool Play(const wchar_t* filePath, bool loop);

    //音楽を停止する
    void Stop();
};