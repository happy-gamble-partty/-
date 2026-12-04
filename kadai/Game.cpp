#include "Game.h"
#include <stdio.h>

//---------------------------------------
// 座標・設定値.
//---------------------------------------
namespace
{
    const RECT TITLE_IMAGE =    { 0, 0, WND_W, WND_H };
    const RECT EGG_IMAGE =      { 240, 65, 560, 385  };
    const RECT MONSTER_IMAGE =  { 270, 65, 530, 325  };
    const RECT OVER_IMAGE =     { 240, 65, 560, 385  };
    const RECT NEWGAME_BUTTON = { 300, 320, 500, 365 };
    const RECT CONTINUE_BUTTON ={ 300, 380, 500, 425 };
    const RECT EXIT_BUTTON =    { 300, 440, 500, 485 };
    const RECT TRAINING_BUTTON ={ 140, 460, 390, 515 };
    const RECT REST_BUTTON =    { 410, 460, 660, 515 };
    const RECT FOOD_BUTTON =    { 140, 530, 390, 585 };
    const RECT SAVE_BUTTON =    { 410, 530, 660, 585 };
    const RECT EGG_SAVE_BUTTON ={ 250, 540, 550, 585 };
    const RECT TITLE_BUTTON =   { 250, 500, 550, 545 };
    const ULONGLONG HUNGER_INTERVAL = 10000;

    const char* SAVE_FILE = "save.dat";
}

//---------------------------------------
// コンストラクタ.
//---------------------------------------
Game::Game()
    : m_hWnd(nullptr)
    , m_hScreenDC(nullptr)
    , m_hMemDC(nullptr)
    , m_hFont(nullptr)
    , m_hScreenBmp(nullptr)
    , m_hOldScreenBmp(nullptr)
    , m_hTitle(nullptr)
    , m_hEgg(nullptr)
    , m_hBaby(nullptr)
    , m_hAdult(nullptr)
    , m_hGameOver(nullptr)
    , m_hBackground(nullptr)
    , m_hMinigame(nullptr)
    , m_Scene(enScene::Title)
    , m_Stage(enStage::StageEgg)
    , m_HP(HP_MAX)
    , m_Hunger(HUNGER_MAX)
    , m_Growth(0)
    , m_EggCnt(0)
    , m_TrainingCnt(0)
    , m_TrainingTimes(0)
    , m_TrainingGain(0)
    , m_TrainingTime(0)
    , m_HungerTime(0)
    , m_BGMTime(0)
    , m_BGMNo(-1)
{
}

//---------------------------------------
// デストラクタ.
//---------------------------------------
Game::~Game()
{
    Destroy();
}

//---------------------------------------
// ゲームの初期化.
//---------------------------------------
void Game::InitializeGame()
{
    m_Stage = enStage::StageEgg;

    m_HP = HP_MAX;
    m_Hunger = HUNGER_MAX;
    m_Growth = 0;
    m_EggCnt = 0;

    m_TrainingCnt = 0;
    m_TrainingTimes = 0;
    m_TrainingGain = 0;
    m_TrainingTime = 0;

    m_HungerTime = GetTickCount64();
}

//---------------------------------------
// 構築関数.
//---------------------------------------
bool Game::Create(HWND hWnd)
{
    m_hWnd = hWnd;

    HDC hDC = GetDC(hWnd);

    if (hDC == nullptr)
        return false;

    m_hScreenDC = CreateCompatibleDC(hDC);
    m_hMemDC = CreateCompatibleDC(hDC);

    m_hScreenBmp = CreateCompatibleBitmap(
        hDC, WND_W, WND_H);

    ReleaseDC(hWnd, hDC);

    if (m_hScreenDC == nullptr ||
        m_hMemDC == nullptr ||
        m_hScreenBmp == nullptr)
    {
        return false;
    }

    m_hOldScreenBmp = SelectObject(
        m_hScreenDC, m_hScreenBmp);

    if (m_hOldScreenBmp == nullptr ||
        m_hOldScreenBmp == HGDI_ERROR)
    {
        m_hOldScreenBmp = nullptr;
        return false;
    }

    //フォントの作成.
    m_hFont = CreateFontA(
        24,
        0,
        0,
        0,
        FW_BOLD,
        FALSE,
        FALSE,
        FALSE,
        SHIFTJIS_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE,
        "Meiryo"
    );

    //---------------------------------------
    // 画像の読み込み.
    //---------------------------------------
    LoadBmp(&m_hTitle,"Data\\BMP\\title.bmp");

    LoadBmp(&m_hEgg,"Data\\BMP\\egg.bmp");

    LoadBmp(&m_hBaby,"Data\\BMP\\baby.bmp");

    LoadBmp(&m_hAdult,"Data\\BMP\\adult.bmp");

    LoadBmp(&m_hGameOver,"Data\\BMP\\gameover.bmp");

    LoadBmp(&m_hBackground,"Data\\BMP\\background.bmp");

    //---------------------------------------
    // BGMの読み込み.
    //---------------------------------------
    const char* bgm[BGM_MAX] = {
        "Data\\BGM\\Title.mp3",
        "Data\\BGM\\GameMain.mp3",
        "Data\\BGM\\GameOver.mp3",
        "Data\\BGM\\GameClear.mp3"
    };

    for (int i = 0; i < BGM_MAX; i++)
    {
        char alias[16] = "";

        sprintf_s(alias, "BGM%d", i + 1);

        m_BGM[i].Open(bgm[i], alias, hWnd);
    }

    //---------------------------------------
    // SEの読み込み.
    //---------------------------------------
    const char* se[SE_MAX] = {
        "Data\\SE\\egg.mp3",
        "Data\\SE\\heal.mp3",
        "Data\\SE\\paku.mp3",
        "Data\\SE\\pi.mp3"
    };

    for (int i = 0; i < SE_MAX; i++)
    {
        char alias[16] = "";

        sprintf_s(alias, "SE%d", i + 1);

        m_SE[i].Open(se[i], alias, hWnd);
    }

    InitializeGame();

    ChangeScene(enScene::Title);

    return true;
}

//---------------------------------------
// 解放処理.
//---------------------------------------
void Game::Destroy()
{
    //効果音の解放.
    for (int i = 0; i < SE_MAX; i++)
    {
        m_SE[i].Close();
    }

    //BGMの解放.
    for (int i = 0; i < BGM_MAX; i++)
    {
        m_BGM[i].Close();
    }

    m_BGMNo = -1;

    //フォントの解放.
    if (m_hFont != nullptr)
    {
        DeleteObject(m_hFont);

        m_hFont = nullptr;
    }

    //元のビットマップに戻す.
    if (m_hScreenDC != nullptr &&
        m_hOldScreenBmp != nullptr)
    {
        SelectObject(m_hScreenDC, m_hOldScreenBmp);
    }

    m_hOldScreenBmp = nullptr;

    //DCの解放.
    if (m_hScreenDC != nullptr)
        DeleteDC(m_hScreenDC);

    if (m_hMemDC != nullptr)
        DeleteDC(m_hMemDC);

    m_hScreenDC = nullptr;
    m_hMemDC = nullptr;

    //画像の解放.
    HBITMAP* images[] = {
        &m_hScreenBmp,
        &m_hTitle,
        &m_hEgg,
        &m_hBaby,
        &m_hAdult,
        &m_hGameOver,
        &m_hBackground,
    };

    for (int i = 0;
        i < (int)(sizeof(images) / sizeof(images[0]));
        i++)
    {
        if (*images[i] != nullptr)
            DeleteObject(*images[i]);

        *images[i] = nullptr;
    }

    m_hWnd = nullptr;
}

//---------------------------------------
// シーン変更とBGM切り替え.
//---------------------------------------
void Game::ChangeScene(enScene scene)
{
    if (m_Scene == scene && m_BGMNo >= 0)
        return;

    int nextBGM = BGM_GAME_MAIN;

    if (scene == enScene::Title)
    {
        nextBGM = BGM_TITLE;
    }
    else if (scene == enScene::GameOver)
    {
        nextBGM = BGM_GAME_OVER;
    }
    else if (scene == enScene::GameClear)
    {
        nextBGM = BGM_GAME_CLEAR;
    }
    //シーンの変更.
    m_Scene = scene;

    //現在のBGMと違う場合だけ切り替える.
    if (m_BGMNo != nextBGM)
    {
        if (m_BGMNo >= 0)
        {
            m_BGM[m_BGMNo].Stop();
        }

        m_BGMNo = nextBGM;

        m_BGM[m_BGMNo].SeekToStart();
        m_BGM[m_BGMNo].Play();
    }

    //時間の初期化.
    m_HungerTime = GetTickCount64();
    m_BGMTime = m_HungerTime;

    //再描画.
    InvalidateRect(m_hWnd, nullptr, FALSE);
}

//---------------------------------------
// 更新関数.
//---------------------------------------
void Game::Update()
{
    ULONGLONG nowTime = GetTickCount64();

    //BGMのループ再生.
    //ゲームオーバーBGMはループさせない.
    if (m_BGMNo >= 0 &&
        m_BGMNo != BGM_GAME_OVER &&
        nowTime - m_BGMTime >= 100)
    {
        m_BGM[m_BGMNo].PlayLoop();

        m_BGMTime = nowTime;
    }

    //トレーニング中の処理.
    if (m_Scene == enScene::Train)
    {
        ULONGLONG progress =
            nowTime - m_TrainingTime;

        //制限時間終了.
        if (progress >= TRAINING_TIME)
        {
            FinishTraining();
        }

        InvalidateRect(m_hWnd, nullptr, FALSE);

        return;
    }

    //育成中の空腹度減少.
    if (m_Scene == enScene::GameMain)
    {
        if (nowTime - m_HungerTime >= HUNGER_INTERVAL)
        {
            ULONGLONG count =
                (nowTime - m_HungerTime)
                / HUNGER_INTERVAL;

            m_HungerTime += count * HUNGER_INTERVAL;

            if (count >= 20)
            {
                m_Hunger = 0;
            }
            else
            {
                m_Hunger -= (int)count * 5;
            }

            CheckGameOver();

            InvalidateRect(m_hWnd, nullptr, FALSE);
        }
    }
}

//---------------------------------------
// トレーニング開始.
//---------------------------------------
void Game::Training()
{
    //クリック回数と獲得成長度の初期化.
    m_TrainingCnt = 0;
    m_TrainingGain = 0;

    //トレーニング画面へ.
    ChangeScene(enScene::Train);

    //開始時刻の取得.
    m_TrainingTime = GetTickCount64();
}

//---------------------------------------
// トレーニング終了処理.
//---------------------------------------
void Game::FinishTraining()
{
    if (m_Scene != enScene::Train)
        return;

    //トレーニング実施回数を増やす.
    if (m_TrainingTimes >= 0)
    {
        m_TrainingTimes++;
    }

    //HPと空腹度の消費.
    m_HP -= 10;
    m_Hunger -= 15;

    //ゲームオーバー判定.
    CheckGameOver();

    if (m_Scene == enScene::GameOver)
        return;

    //クリック数から成長度を計算する.
    m_TrainingGain = m_TrainingCnt / TRAINING_RATE;

    //トレーニングで得られる成長度の上限.
    if (m_TrainingGain > TRAINING_MAX)
    {
        m_TrainingGain = TRAINING_MAX;
    }

    //成長度100を超えないようにする.
    if (m_Growth + m_TrainingGain > GROWTH_MAX)
    {
        m_TrainingGain = GROWTH_MAX - m_Growth;
    }

    //成長度の加算.
    m_Growth += m_TrainingGain;

    //ゲームクリア判定.
    if (m_Growth >= GROWTH_MAX)
    {
        m_Growth = GROWTH_MAX;

        m_Stage = enStage::Adult;

        ChangeScene(enScene::GameClear);
    }
    else
    {
        ChangeScene(enScene::Result);
    }
}

//---------------------------------------
// 休憩処理.
//---------------------------------------
void Game::Rest()
{
    //体力の回復.
    m_HP += 20;

    if (m_HP > HP_MAX)
        m_HP = HP_MAX;

    //成長度の減少.
    m_Growth -= 5;

    if (m_Growth < 0)
        m_Growth = 0;

    //回復音.
    m_SE[SE_HEAL].PlaySE();
}

//---------------------------------------
// 食事処理.
//---------------------------------------
void Game::Feed()
{
    //空腹度の回復.
    m_Hunger += 25;

    if (m_Hunger > HUNGER_MAX)
        m_Hunger = HUNGER_MAX;

    //食事音.
    m_SE[SE_FOOD].PlaySE();
}

//---------------------------------------
// ゲームオーバー判定.
//---------------------------------------
void Game::CheckGameOver()
{
    if (m_HP < 0)
        m_HP = 0;

    if (m_Hunger < 0)
        m_Hunger = 0;

    if (m_HP == 0 || m_Hunger == 0)
    {
        ChangeScene(enScene::GameOver);
    }
}

//---------------------------------------
// クリック処理.
//---------------------------------------
void Game::OnClick(int x, int y)
{
    switch (m_Scene)
    {
        //---------------------------------------
        // タイトル画面.
        //---------------------------------------
    case enScene::Title:

        //はじめから.
        if (IsHit(NEWGAME_BUTTON, x, y))
        {
            m_SE[SE_CLICK].PlaySE();

            InitializeGame();

            ChangeScene(enScene::Egg);
        }

        //つづきから.
        else if (IsHit(CONTINUE_BUTTON, x, y))
        {
            m_SE[SE_CLICK].PlaySE();

            if (Load() == true)
            {
                if (m_Stage == enStage::StageEgg)
                {
                    ChangeScene(enScene::Egg);
                }
                else if (m_Stage == enStage::Adult)
                {
                    ChangeScene(enScene::GameClear);
                }
                else
                {
                    ChangeScene(enScene::GameMain);
                }
            }
            else
            {
                MessageBoxA(
                    m_hWnd,
                    "セーブデータがありません",
                    "エラー！",
                    MB_OK
                );
            }
        }

        //ゲーム終了.
        else if (IsHit(EXIT_BUTTON, x, y))
        {
            m_SE[SE_CLICK].PlaySE();

            PostMessageA(m_hWnd, WM_CLOSE, 0, 0);
        }

        break;

        //---------------------------------------
        // 卵画面.
        //---------------------------------------
    case enScene::Egg:

        if (IsHit(EGG_IMAGE, x, y))
        {
            m_EggCnt++;

            //孵化判定.
            if (m_EggCnt >= HATCH_MAX)
            {
                m_EggCnt = HATCH_MAX;

                m_Stage = enStage::Baby;

                ChangeScene(enScene::GameMain);

                //卵が割れる音.
                m_SE[SE_HATCH].PlaySE();
            }
            else
            {
                m_SE[SE_CLICK].PlaySE();
            }
        }

        //保存してタイトルへ.
        else if (IsHit(EGG_SAVE_BUTTON, x, y))
        {
            SaveAndTitle();
        }

        break;

        //---------------------------------------
        // 育成画面.
        //---------------------------------------
    case enScene::GameMain:

        Update();

        if (m_Scene != enScene::GameMain)
            break;

        //トレーニング.
        if (IsHit(TRAINING_BUTTON, x, y))
        {
            m_SE[SE_CLICK].PlaySE();

            Training();
        }

        //休憩.
        else if (IsHit(REST_BUTTON, x, y))
        {
            Rest();
        }

        //食事.
        else if (IsHit(FOOD_BUTTON, x, y))
        {
            Feed();
        }

        //保存してタイトルへ.
        else if (IsHit(SAVE_BUTTON, x, y))
        {
            SaveAndTitle();
        }

        break;

        //---------------------------------------
        // トレーニング画面.
        //---------------------------------------
    case enScene::Train:

        //クリック前に制限時間を確認する.
        Update();

        if (m_Scene != enScene::Train)
            break;

        //モンスターのクリック判定.
        if (IsHit(MONSTER_IMAGE, x, y))
        {
            m_TrainingCnt++;

            m_SE[SE_CLICK].PlaySE();
        }

        break;

        //---------------------------------------
        // トレーニング結果画面.
        //---------------------------------------
    case enScene::Result:

        if (IsHit(TITLE_BUTTON, x, y))
        {
            m_SE[SE_CLICK].PlaySE();

            ChangeScene(enScene::GameMain);
        }

        break;

        //---------------------------------------
        // ゲームクリア画面.
        //---------------------------------------
    case enScene::GameClear:

        if (IsHit(TITLE_BUTTON, x, y))
        {
            SaveAndTitle();
        }

        break;

        //---------------------------------------
        // ゲームオーバー画面.
        //---------------------------------------
    case enScene::GameOver:

        if (IsHit(TITLE_BUTTON, x, y))
        {
            m_SE[SE_CLICK].PlaySE();

            ChangeScene(enScene::Title);
        }

        break;
    }

    //再描画.
    InvalidateRect(m_hWnd, nullptr, FALSE);
}

//---------------------------------------
// セーブファイルの存在確認.
//---------------------------------------
bool Game::HasSaveData() const
{
    DWORD attr = GetFileAttributesA(SAVE_FILE);

    return attr != INVALID_FILE_ATTRIBUTES &&
        (attr & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

//---------------------------------------
// セーブ処理.
//---------------------------------------
bool Game::Save()
{
    FILE* fp = nullptr;

    if (fopen_s(&fp, "save.tmp", "w") != 0)
        return false;

    //ゲーム情報の書き込み.
    int result = fprintf(
        fp,
        "MF2\n%d %d %d %d %d %d\n",
        (int)m_Stage,
        m_HP,
        m_Hunger,
        m_Growth,
        m_EggCnt,
        m_TrainingTimes
    );

    int closeResult = fclose(fp);

    //書き込み失敗時.
    if (result < 0 || closeResult != 0)
    {
        DeleteFileA("save.tmp");

        return false;
    }

    //一時ファイルをセーブファイルに置き換える.
    if (MoveFileExA(
        "save.tmp",
        SAVE_FILE,
        MOVEFILE_REPLACE_EXISTING) == FALSE)
    {
        DeleteFileA("save.tmp");

        return false;
    }

    return true;
}

//---------------------------------------
// ロード処理.
//---------------------------------------
bool Game::Load()
{
    FILE* fp = nullptr;

    if (fopen_s(&fp, SAVE_FILE, "r") != 0)
        return false;

    char version[8] = "";

    int stage = 0;
    int hp = 0;
    int hunger = 0;
    int growth = 0;
    int eggCnt = 0;
    int trainingTimes = 0;

    //セーブデータのバージョン確認.
    if (fscanf_s(
        fp,
        "%7s",
        version,
        (unsigned)sizeof(version)) != 1)
    {
        fclose(fp);

        return false;
    }

    int result = 0;
    int expected = 0;

    //新しいセーブデータ.
    if (lstrcmpA(version, "MF2") == 0)
    {
        result = fscanf_s(
            fp,
            "%d%d%d%d%d%d",
            &stage,
            &hp,
            &hunger,
            &growth,
            &eggCnt,
            &trainingTimes
        );

        expected = 6;
    }

    //以前のセーブデータ.
    else if (lstrcmpA(version, "MF1") == 0)
    {
        result = fscanf_s(
            fp,
            "%d%d%d%d%d",
            &stage,
            &hp,
            &hunger,
            &growth,
            &eggCnt
        );

        expected = 5;

        //以前のデータには実施回数がない.
        if (stage != StageEgg)
            trainingTimes = -1;
    }
    else
    {
        fclose(fp);

        return false;
    }

    fclose(fp);

    //読み込み結果の確認.
    if (result != expected)
        return false;

    //データの範囲確認.
    if (stage < StageEgg || stage > Adult ||
        hp <= 0 || hp > HP_MAX ||
        hunger <= 0 || hunger > HUNGER_MAX ||
        growth < 0 || growth > GROWTH_MAX ||
        eggCnt < 0 || eggCnt > HATCH_MAX ||
        trainingTimes < -1)
    {
        return false;
    }

    //卵の状態の確認.
    if (stage == StageEgg &&
        (eggCnt >= HATCH_MAX ||
            growth != 0 ||
            trainingTimes != 0))
    {
        return false;
    }

    //孵化済みの状態の確認.
    if (stage != StageEgg && eggCnt != HATCH_MAX)
        return false;

    //幼体の成長度確認.
    if (stage == Baby && growth >= GROWTH_MAX)
        return false;

    //読み込んだデータを反映する.
    m_Stage = (enStage)stage;

    m_HP = hp;
    m_Hunger = hunger;
    m_Growth = (stage == Adult) ? GROWTH_MAX : growth;
    m_EggCnt = eggCnt;
    m_TrainingTimes = trainingTimes;

    m_TrainingCnt = 0;
    m_TrainingGain = 0;
    m_TrainingTime = 0;

    return true;
}

//---------------------------------------
// セーブしてタイトルへ戻る.
//---------------------------------------
void Game::SaveAndTitle()
{
    m_SE[SE_CLICK].PlaySE();

    if (Save() == true)
    {
        ChangeScene(enScene::Title);
    }
    else
    {
        MessageBoxA(
            m_hWnd,
            "Save failed.",
            "Error",
            MB_OK
        );
    }
}

//---------------------------------------
// 描画関数.
//---------------------------------------
void Game::Draw()
{
    if (m_hScreenDC == nullptr)
        return;

    RECT screen = { 0, 0, WND_W, WND_H };

    //裏画面の初期化.
    FillRect(
        m_hScreenDC,
        &screen,
        (HBRUSH)GetStockObject(WHITE_BRUSH)
    );

    SetBkMode(m_hScreenDC, TRANSPARENT);

    SetTextColor(m_hScreenDC, RGB(0, 0, 0));

    char buf[128] = "";

    //---------------------------------------
    // 背景描画.
    //---------------------------------------
    HBITMAP background = nullptr;

    int panelTop = 330;

    //卵画面の背景.
    if (m_Scene == enScene::Egg)
    {
        background = m_hBackground;

        panelTop = 390;
    }

    //育成画面・クリア画面の背景.
    else if (m_Scene == enScene::GameMain ||
        m_Scene == enScene::GameClear)
    {
        background = m_hBackground;
    }

    //トレーニング・結果画面の背景.
    else if (m_Scene == enScene::Train ||
        m_Scene == enScene::Result)
    {
        background = m_hMinigame;

        if (background == nullptr)
            background = m_hBackground;

        if (m_Scene == enScene::Result)
            panelTop = 300;
    }

    //背景を描画する.
    if (background != nullptr)
    {
        //背景とキャラクターの足元を合わせる.
        int offset = panelTop - WND_H + 50;

        DrawBmp(
            background,
            { 0, offset, WND_W, WND_H + offset }
        );

        //UI部分の背景色.
        RECT panel = {
            0, panelTop, WND_W, WND_H
        };

        HBRUSH brush = CreateSolidBrush(
            RGB(255, 247, 225));

        if (brush != nullptr)
        {
            FillRect(m_hScreenDC, &panel, brush);

            DeleteObject(brush);
        }

        //上部の見出し部分.
        RECT header = {
            0,
            0,
            WND_W,
            m_Scene == enScene::Result ? 80 : 55
        };

        FillRect(
            m_hScreenDC,
            &header,
            (HBRUSH)GetStockObject(WHITE_BRUSH)
        );
    }

    //---------------------------------------
    // シーンごとの描画.
    //---------------------------------------
    switch (m_Scene)
    {
        //---------------------------------------
        // タイトル画面.
        //---------------------------------------
    case enScene::Title:

        DrawBmp(m_hTitle, TITLE_IMAGE);
        DrawButton(NEWGAME_BUTTON, "はじめから");
        DrawButton(CONTINUE_BUTTON, "つづきから");
        DrawButton(EXIT_BUTTON, "やめる");

        break;
        //---------------------------------------
        // 卵画面.
        //---------------------------------------
    case enScene::Egg:

        DrawLabel(
            { 0, 10, WND_W, 55 },
            "たまごをクリックして孵化させよう!"
        );

        //卵の描画.
        if (m_hEgg != nullptr)
        {
            DrawBmp(m_hEgg, EGG_IMAGE, true);
        }
        else
        {
            Ellipse(m_hScreenDC, 275, 65, 525, 385);
        }

        //クリック数.
        sprintf_s(
            buf,
            "クリック数 : %d / %d",
            m_EggCnt,
            HATCH_MAX
        );

        DrawLabel({ 0, 390, WND_W, 430 }, buf);

        //孵化ゲージ.
        DrawBar(
            { 200, 435, 600, 455 },
            m_EggCnt,
            HATCH_MAX,
            RGB(80, 150, 220)
        );

        DrawButton(
            EGG_SAVE_BUTTON,
            "セーブしてタイトルへ"
        );

        break;

        //---------------------------------------
        // 育成画面.
        //---------------------------------------
    case enScene::GameMain:

        //モンスターの描画.
        if (m_Stage == enStage::Adult)
        {
            DrawLabel(
                { 0, 10, WND_W, 55 },
                "Adult Monster"
            );

            DrawBmp(m_hAdult, MONSTER_IMAGE, true);
        }
        else
        {
            DrawLabel(
                { 0, 10, WND_W, 55 },
                "Baby Monster"
            );

            DrawBmp(m_hBaby, MONSTER_IMAGE, true);
        }

        //体力.
        sprintf_s(
            buf,
            "体力 : %d / %d",
            m_HP,
            HP_MAX
        );

        DrawLabel({ 80, 330, 280, 365 }, buf);

        DrawBar(
            { 300, 340, 720, 360 },
            m_HP,
            HP_MAX,
            RGB(210, 70, 70)
        );

        //空腹度.
        sprintf_s(
            buf,
            "空腹度 : %d / %d",
            m_Hunger,
            HUNGER_MAX
        );

        DrawLabel({ 80, 370, 280, 405 }, buf);

        DrawBar(
            { 300, 380, 720, 400 },
            m_Hunger,
            HUNGER_MAX,
            RGB(80, 170, 80)
        );

        //成長度.
        sprintf_s(
            buf,
            "成長度 : %d / %d",
            m_Growth,
            GROWTH_MAX
        );

        DrawLabel({ 80, 410, 280, 445 }, buf);

        DrawBar(
            { 300, 420, 720, 440 },
            m_Growth,
            GROWTH_MAX,
            RGB(80, 150, 220)
        );

        //操作ボタン.
        DrawButton(TRAINING_BUTTON, "トレーニング");
        DrawButton(REST_BUTTON, "きゅうけい");
        DrawButton(FOOD_BUTTON, "ごはん");
        DrawButton(SAVE_BUTTON, "セーブしてタイトルへ");

        break;

        //---------------------------------------
        // トレーニング画面.
        //---------------------------------------
    case enScene::Train:
    {
        //残り時間の計算.
        ULONGLONG progress =
            GetTickCount64() - m_TrainingTime;

        int remain = 0;

        if (progress < TRAINING_TIME)
        {
            remain = TRAINING_TIME - (int)progress;
        }

        //残り時間の表示.
        sprintf_s(
            buf,
            "残り時間 : %.1f 秒",
            remain / 1000.0
        );

        DrawLabel({ 0, 10, WND_W, 55 }, buf);

        //モンスターの描画.
        DrawBmp(m_hBaby, MONSTER_IMAGE, true);

        //クリック数.
        sprintf_s(
            buf,
            "クリック数 : %d",
            m_TrainingCnt
        );

        DrawLabel({ 0, 340, WND_W, 385 }, buf);

        //獲得予定の成長度.
        int gain = m_TrainingCnt / TRAINING_RATE;

        if (gain > TRAINING_MAX)
            gain = TRAINING_MAX;

        if (gain > GROWTH_MAX - m_Growth)
            gain = GROWTH_MAX - m_Growth;

        sprintf_s(buf, "成長度 +%d", gain);

        DrawLabel({ 0, 390, WND_W, 435 }, buf);

        //制限時間ゲージ.
        DrawBar(
            { 150, 460, 650, 490 },
            remain,
            TRAINING_TIME,
            RGB(80, 150, 220)
        );

        DrawLabel(
            { 0, 510, WND_W, 560 },
            "モンスターをクリックしよう！"
        );

        break;
    }

    //---------------------------------------
    // トレーニング結果画面.
    //---------------------------------------
    case enScene::Result:

        DrawLabel(
            { 0, 30, WND_W, 80 },
            "トレーニング結果"
        );

        DrawBmp(
            m_hBaby,
            { 300, 90, 500, 290 },
            true
        );

        //クリック数の表示.
        sprintf_s(
            buf,
            "クリック数 : %d",
            m_TrainingCnt
        );

        DrawLabel({ 0, 300, WND_W, 340 }, buf);

        //成長度の表示.
        sprintf_s(
            buf,
            "成長度 +%d",
            m_TrainingGain
        );

        DrawLabel({ 0, 350, WND_W, 390 }, buf);

        //消費したステータス.
        DrawLabel(
            { 0, 400, WND_W, 440 },
            "体力 -10 / 空腹度 -15"
        );

        DrawButton(TITLE_BUTTON, "育成に戻る");

        break;

        //---------------------------------------
        // ゲームクリア画面.
        //---------------------------------------
    case enScene::GameClear:
    {
        DrawLabel(
            { 0, 10, WND_W, 55 },
            "GAME CLEAR!!"
        );

        //成体モンスターの描画.
        DrawBmp(m_hAdult, MONSTER_IMAGE, true);

        //トレーニング実施回数.
        if (m_TrainingTimes >= 0)
        {
            sprintf_s(
                buf,
                "トレーニング回数 : %d",
                m_TrainingTimes
            );
        }
        else
        {
            sprintf_s(
                buf,
                "トレーニング回数 : 不明"
            );
        }

        DrawLabel({ 0, 340, WND_W, 380 }, buf);

        //ランク判定.
        const char* rank = "-";

        if (m_TrainingTimes > 0)
        {
            if (m_TrainingTimes <= 5)
                rank = "S";

            else if (m_TrainingTimes <= 7)
                rank = "A";

            else if (m_TrainingTimes <= 10)
                rank = "B";

            else
                rank = "C";
        }

        //ランク表示.
        sprintf_s(buf, "RANK : %s", rank);

        DrawLabel({ 0, 390, WND_W, 440 }, buf);

        DrawButton(
            TITLE_BUTTON,
            "セーブしてタイトルへ"
        );

        break;
    }

    //---------------------------------------
    // ゲームオーバー画面.
    //---------------------------------------
    case enScene::GameOver:

        DrawLabel(
            { 0, 10, WND_W, 55 },
            "ゲームオーバー"
        );

        DrawBmp(m_hGameOver, OVER_IMAGE);

        DrawLabel(
            { 0, 400, WND_W, 450 },
            m_HP == 0 ? "衰弱死" : "餓死"
        );

        DrawButton(TITLE_BUTTON, "タイトルへ");

        break;
    }
}

//---------------------------------------
// BMP画像の描画.
//---------------------------------------
void Game::DrawBmp(
    HBITMAP hBmp,
    RECT rect,
    bool transparent)
{
    if (hBmp == nullptr)
    {
        DrawLabel(rect, "No Image");

        return;
    }

    BITMAP bmp = {};

    if (GetObjectA(hBmp, sizeof(bmp), &bmp) == 0)
        return;

    HGDIOBJ oldBmp = SelectObject(m_hMemDC, hBmp);

    if (oldBmp == nullptr || oldBmp == HGDI_ERROR)
        return;

    //画像の描画サイズ.
    int w = rect.right - rect.left;
    int h = rect.bottom - rect.top;

    //透過描画.
    if (transparent == true)
    {
        TransparentBlt(
            m_hScreenDC,
            rect.left,
            rect.top,
            w,
            h,
            m_hMemDC,
            0,
            0,
            bmp.bmWidth,
            bmp.bmHeight,
            RGB(0, 255, 0)
        );
    }

    //通常描画.
    else
    {
        StretchBlt(
            m_hScreenDC,
            rect.left,
            rect.top,
            w,
            h,
            m_hMemDC,
            0,
            0,
            bmp.bmWidth,
            bmp.bmHeight,
            SRCCOPY
        );
    }

    //元の画像に戻す.
    SelectObject(m_hMemDC, oldBmp);
}

//---------------------------------------
// 文字描画.
//---------------------------------------
void Game::DrawLabel(RECT rect, const char* text)
{
    HGDIOBJ hOldFont = nullptr;

    //フォントの設定.
    if (m_hFont != nullptr)
    {
        hOldFont = SelectObject(
            m_hScreenDC, m_hFont);
    }

    //文字の描画.
    DrawTextA(
        m_hScreenDC,
        text,
        -1,
        &rect,
        DT_CENTER |
        DT_VCENTER |
        DT_SINGLELINE |
        DT_NOPREFIX
    );

    //元のフォントに戻す.
    if (hOldFont != nullptr &&
        hOldFont != HGDI_ERROR)
    {
        SelectObject(m_hScreenDC, hOldFont);
    }
}

//---------------------------------------
// ボタン描画.
//---------------------------------------
void Game::DrawButton(RECT rect, const char* text)
{
    //ボタンの背景色.
    HBRUSH brush = CreateSolidBrush(
        RGB(235, 246, 202));

    if (brush != nullptr)
    {
        FillRect(m_hScreenDC, &rect, brush);

        DeleteObject(brush);
    }
    else
    {
        FillRect(
            m_hScreenDC,
            &rect,
            GetSysColorBrush(COLOR_BTNFACE)
        );
    }

    //ボタンの枠.
    FrameRect(
        m_hScreenDC,
        &rect,
        GetSysColorBrush(COLOR_WINDOWFRAME)
    );

    //ボタンの文字.
    DrawLabel(rect, text);
}

//---------------------------------------
// ゲージ描画.
//---------------------------------------
void Game::DrawBar(
    RECT rect,
    int value,
    int maxValue,
    COLORREF color)
{
    if (maxValue <= 0)
        return;

    if (value < 0)
        value = 0;

    if (value > maxValue)
        value = maxValue;

    //ゲージの背景.
    FillRect(
        m_hScreenDC,
        &rect,
        GetSysColorBrush(COLOR_BTNFACE)
    );

    //現在の値に応じたゲージの幅.
    RECT bar = rect;

    bar.right = bar.left +
        (rect.right - rect.left) * value / maxValue;

    HBRUSH hBrush = CreateSolidBrush(color);

    //ゲージの描画.
    if (hBrush != nullptr)
    {
        FillRect(m_hScreenDC, &bar, hBrush);

        DeleteObject(hBrush);
    }

    //ゲージの枠.
    FrameRect(
        m_hScreenDC,
        &rect,
        (HBRUSH)GetStockObject(BLACK_BRUSH)
    );
}

//---------------------------------------
// 画像の読み込み.
//---------------------------------------
bool LoadBmp(HBITMAP* phBmp, const char* fileName)
{
    *phBmp = (HBITMAP)LoadImageA(
        nullptr,
        fileName,
        IMAGE_BITMAP,
        0,
        0,
        LR_LOADFROMFILE | LR_CREATEDIBSECTION
    );

    if (*phBmp == nullptr)
    {
        OutputDebugStringA("BMP load failed: ");

        OutputDebugStringA(fileName);

        OutputDebugStringA("\n");

        return false;
    }

    return true;
}

//---------------------------------------
// クリックの当たり判定.
//---------------------------------------
bool IsHit(const RECT& rect, int x, int y)
{
    return x >= rect.left &&
        x < rect.right &&
        y >= rect.top &&
        y < rect.bottom;
}