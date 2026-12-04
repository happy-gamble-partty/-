#pragma once
#include <Windows.h>
#include "Global.h"
#include "Sound.h"

#pragma comment( lib, "msimg32.lib" )

//ゲームクラス.
class Game
{
public:
    //---------------------------------------
    // 定数宣言.
    //---------------------------------------
    static const int HP_MAX = 100;
    static const int HUNGER_MAX = 100;
    static const int HATCH_MAX = 20;
    static const int GROWTH_MAX = 100;
    static const int TRAINING_TIME = 10000;
    static const int TRAINING_MAX = 30;
    static const int TRAINING_RATE = 2;
    static const int BGM_MAX = 4;
    static const int SE_MAX = 4;

    //---------------------------------------
    // 列挙型宣言.
    //---------------------------------------
    enum enScene
    {
        Title,
        Egg,
        GameMain,
        GameOver,
        Train,
        Result,
        GameClear,
    };

    enum enStage
    {
        StageEgg = 0,
        Baby,
        Adult,
    };

    enum enBGM
    {
        BGM_TITLE,
        BGM_GAME_MAIN,
        BGM_GAME_OVER,
        BGM_GAME_CLEAR,
    };

    enum enSE
    {
        SE_HATCH,
        SE_HEAL,
        SE_FOOD,
        SE_CLICK,
    };

public:
    Game();
    ~Game();
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    bool Create(HWND hWnd);
    void Destroy();
    void InitializeGame();
    void Update();
    void Draw();
    void OnClick(int x, int y);

    HDC GetScreenDC() const
    {
        return m_hScreenDC;
    }

    bool IsTitle() const
    {
        return m_Scene == enScene::Title;
    }

private:
    void ChangeScene(enScene scene);
    void Training();
    void FinishTraining();
    void Rest();
    void Feed();
    void CheckGameOver();
    bool HasSaveData() const;
    bool Save();
    bool Load();
    void SaveAndTitle();

    void DrawBmp(HBITMAP hBmp, RECT rect,
        bool transparent = false);

    void DrawLabel(RECT rect, const char* text);
    void DrawButton(RECT rect, const char* text);

    void DrawBar(RECT rect, int value,
        int maxValue, COLORREF color);

private:
    HWND       m_hWnd;
    HDC        m_hScreenDC;
    HDC        m_hMemDC;
    HFONT      m_hFont;
    HBITMAP    m_hScreenBmp;
    HGDIOBJ    m_hOldScreenBmp;

    //画像.
    HBITMAP    m_hTitle;
    HBITMAP    m_hEgg;
    HBITMAP    m_hBaby;
    HBITMAP    m_hAdult;
    HBITMAP    m_hGameOver;
    HBITMAP    m_hBackground;
    HBITMAP    m_hMinigame;

    //ゲーム情報.
    enScene    m_Scene;
    enStage    m_Stage;
    int        m_HP;
    int        m_Hunger;
    int        m_Growth;
    int        m_EggCnt;

    //トレーニング.
    int        m_TrainingCnt;
    int        m_TrainingTimes;
    int        m_TrainingGain;
    ULONGLONG  m_TrainingTime;

    //時間管理.
    ULONGLONG  m_HungerTime;
    ULONGLONG  m_BGMTime;

    //サウンド.
    CSound     m_BGM[BGM_MAX];
    int        m_BGMNo;
    CSound     m_SE[SE_MAX];
};

//画像の読み込み.
bool LoadBmp(HBITMAP* phBmp, const char* fileName);

//クリックの当たり判定.
bool IsHit(const RECT& rect, int x, int y);