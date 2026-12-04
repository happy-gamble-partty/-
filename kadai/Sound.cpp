#include "Sound.h"
#include <stdio.h>
#include <string.h>

//コンストラクタ.
CSound::CSound()
    : m_hWnd(nullptr)
    , m_sAlias()
    , m_bOpened(false)
{
}

//デストラクタ.
CSound::~CSound()
{
    Close();
}

//音ファイルを開く.
bool CSound::Open(const char* sFileName, const char* sAlias, HWND hWnd)
{
    if (Close() == false) return false;
    if (sFileName == nullptr || sAlias == nullptr) return false;
    if (strlen(sAlias) >= sizeof(m_sAlias)) return false;
    m_hWnd = hWnd;
    strcpy_s(m_sAlias, sizeof(m_sAlias), sAlias);

    char cmd[512] = "";
    if (sprintf_s(cmd, "open \"%s\" alias %s", sFileName, m_sAlias) < 0)
        return false;

    MCIERROR err = mciSendStringA(cmd, nullptr, 0, m_hWnd);
    if (err != 0) {
        char msg[256] = "";
        mciGetErrorStringA(err, msg, sizeof(msg));
        OutputDebugStringA(sFileName);
        OutputDebugStringA(": ");
        OutputDebugStringA(msg);
        OutputDebugStringA("\n");
        return false;
    }
    m_bOpened = true;
    return true;
}

//音ファイルを閉じる.
bool CSound::Close()
{
    if (m_bOpened == false) return true;
    char cmd[512] = "";
    sprintf_s(cmd, "close %s", m_sAlias);
    if (mciSendStringA(cmd, nullptr, 0, nullptr) != 0) return false;
    m_bOpened = false;
    m_hWnd = nullptr;
    m_sAlias[0] = '\0';
    return true;
}

//音を再生する.
bool CSound::Play(bool bNotify)
{
    if (m_bOpened == false) return false;
    char cmd[512] = "";
    if (bNotify == true) sprintf_s(cmd, "play %s notify", m_sAlias);
    else sprintf_s(cmd, "play %s", m_sAlias);
    return mciSendStringA(cmd, nullptr, 0, m_hWnd) == 0;
}

//停止している場合だけ最初から再生する.
//Updateから定期的に呼び出すことでループする.
bool CSound::PlayLoop()
{
    if (IsStopped() == true) {
        if (SeekToStart() == false) return false;
        return Play();
    }
    return false;
}

//音を停止する.
bool CSound::Stop()
{
    if (m_bOpened == false) return false;
    char cmd[512] = "";
    sprintf_s(cmd, "stop %s", m_sAlias);
    return mciSendStringA(cmd, nullptr, 0, m_hWnd) == 0;
}

//音の状態を取得する. sStatusは256文字以上の配列を渡す.
bool CSound::GetStatus(char* sStatus)
{
    if (m_bOpened == false || sStatus == nullptr) return false;
    char cmd[512] = "";
    sprintf_s(cmd, "status %s mode", m_sAlias);
    return mciSendStringA(cmd, sStatus, STR_BUFFER_MAX, m_hWnd) == 0;
}

//停止しているか確認する.
bool CSound::IsStopped()
{
    char sStatus[STR_BUFFER_MAX] = "";
    if (GetStatus(sStatus) == false) return false;
    return strcmp(sStatus, "stopped") == 0;
}

//再生位置を先頭に戻す.
bool CSound::SeekToStart()
{
    if (m_bOpened == false) return false;
    char cmd[512] = "";
    sprintf_s(cmd, "seek %s to start", m_sAlias);
    return mciSendStringA(cmd, nullptr, 0, m_hWnd) == 0;
}

//効果音を先頭から再生する.
bool CSound::PlaySE()
{
    if (m_bOpened == false) return false;
    Stop();
    if (SeekToStart() == false) return false;
    return Play();
}
