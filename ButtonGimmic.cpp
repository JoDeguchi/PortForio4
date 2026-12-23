#include "ButtonGimmic.h"
#include <cmath>
#include <cstdio>

namespace
{
    //  
    constexpr int ERROR_TIMER = 20;
}

// デストラクタ
ButtonGimmic::~ButtonGimmic()
{
    for (auto& button : buttons)
    {
        if (button.graph_hnd != -1)
        {
            DeleteGraph(button.graph_hnd);
        }
    }
}

// 初期化
void ButtonGimmic::Init()
{
    //  各ボタンにデータをいれる
    LoadBottan();
    //  失敗リセット
    ResetProgress();

    isClear = false;
    failed = false;
    failed_timer = 0;
}

void ButtonGimmic::LoadBottan()
{
    //  再初期化時の画像開放
    for (auto& button : buttons)
    {
        if (button.graph_hnd != -1)
        {
            DeleteGraph(button.graph_hnd);
        }
    }
    buttons.clear();

    // ボタン画像４つのパス
    const char* files[4] =
    {
        "data/Red.png",
        "data/Blue.png",
        "data/Green.png",
        "data/Yellow.png"
    };

    //  座標
    struct Position
    {
        int x;
        int y;
    };

    const Position positions[4] =
    {
        { 410, 280 },     // 赤
        { 410, 620 },     // 青
        { 1180, 280 },    // 緑
        { 1180, 620 }     // 黄
    };

    //  １つ１つのボタンに情報を入れる
    for (int i = 0; i < 4; i++)
    {
        Button button;
        //  画像読み込み
        button.graph_hnd = LoadGraph(files[i]);
        //  座標取得
        button.pos_x = positions[i].x;
        button.pos_y = positions[i].y;
        // 画像サイズ取得
        GetGraphSize(
            button.graph_hnd,
            &button.width,
            &button.height
        );
        //  以上の情報よりpush_backする
        buttons.push_back(button);
    }
}



void ButtonGimmic::ResetProgress()
{
    //  ０から開始
    currentStep = 0;

    for (auto& button : buttons)
    {
        button.pushed = false;
    }
}


// 更新処理
void ButtonGimmic::Update(int playerX, int playerY)
{
    //  ギミック解除済みなら関数から抜ける
    if (isClear) return;
    UpdateFailedTimer();
    HandleButtonInput(playerX, playerY);
}


void ButtonGimmic::UpdateFailedTimer()
{
    // 警告表示のカウントダウン
    if (failed)
    {
        failed_timer--;
        if (failed_timer <= 0)
        {
            failed = false;
        }
    }
}

bool ButtonGimmic::CheckCollision(int playerX, int playerY, const Button& button)
{
    // ボタンの中心座標
    int centerX = button.pos_x + button.width / 2;
    int centerY = button.pos_y + button.height / 2;

    // プレイヤーの中心とボタンの中心の距離
    float dx = (float)(playerX - centerX);
    float dy = (float)(playerY - centerY);
    float distance = sqrt(dx * dx + dy * dy);

    //  いい感じの距離
    return distance <=30;
}

void ButtonGimmic::HandleButtonInput(int playerX,int playerY)
{
    for (int i = 0; i < buttons.size(); i++)
    {
        //  書きやすく
        const Button& button = buttons[i];
        // 既に押されたボタンは無視して次のボタンを確認
        if (button.pushed) continue;

        if (CheckCollision(playerX, playerY, button))
        {
            PressButton(i);
            break;
        }
    }
}


void ButtonGimmic::PressButton(int index)
{
    //  押したボタンが順番通りであっていたら
    if (index == correctAnser[currentStep])
    {
        //  そのボタンを押した。にする
        buttons[index].pushed = true;
        //  次のボタンへ
        currentStep++;
        //  すべて正解ならクリア
        if (currentStep >= 4)
        {
            isClear = true;
        }
    }
    else
    {
        //  失敗したらリセット
        ResetProgress();

        failed = true;
        //  エラー背景にする
        failed_timer = ERROR_TIMER;
    }
}


// 描画処理
void ButtonGimmic::Draw() const
{
    for (const auto& button : buttons)
    {
        if (button.graph_hnd != -1)
        {
            //  押されたら縮小。ミスなら戻す
            float scale = button.pushed ? 0.85f : 1.0f;

            int w = static_cast<int>(button.width * scale);
            int h = static_cast<int>(button.height * scale);

            //  中央を維持しながら縮小
            int x = button.pos_x + (button.width - w) / 2;
            int y = button.pos_y + (button.height- h) / 2;

            DrawExtendGraph(x, y, x + w, y + h,
                button.graph_hnd, TRUE);
            
            if (button.pushed)
            {
                DrawCircle(x+45, y+45, 80, GetColor(0, 200, 0), false, 5);
            }
           
        }
    }

    // ギミック解除
    if (isClear)
    {
        DrawString(
            650,
            450,
            "Gimmick Clear!",
            GetColor(255, 255, 0)
        );
    }

    if (failed) {

        // 残り時間に応じてだんだん薄くなる(最大150)
        int alpha = 110 *failed_timer / ERROR_TIMER;

        SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
        DrawFillBox(0, 0, 1700, 1000, GetColor(255, 0, 0));
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
    }
}