#include "Gimmic.h"
#include <cmath>
#include <cstdio>
// デストラクタ
Gimmic::~Gimmic()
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
void Gimmic::Init()
{
    // ボタン画像４つ読み込み
    const char* files[4] =
    {
        "data/Red.png",
        "data/Blue.png",
        "data/Green.png",
        "data/Yellow.png"
    };

    // ボタン配置
    const int positions[4][2] =
    {
        { 410, 280 },     // 赤
        { 410, 620 },     // 青
        { 1180, 280 },    // 緑
        { 1180, 620 }     // 黄
    };

    for (int i = 0; i < 4; i++)
    {
        Button button;

        button.graph_hnd = LoadGraph(files[i]);

        button.pos_x = positions[i][0];
        button.pos_y = positions[i][1];

        // 画像サイズ取得
        GetGraphSize(
            button.graph_hnd,
            &button.width,
            &button.height
        );

        button.pushed = false;

        buttons.push_back(button);
    }

    currentStep = 0;
    isClear = false;
}

void Gimmic::DrawInputOrder() const
{
    int x = 1400;
    int y = 30;

    DrawString(x, y, "Switch Order", GetColor(255, 255, 255));

    const char* colorNames[4] =
    {
        "RED",
        "BLUE",
        "GREEN",
        "YELLOW"
    };

    for (int i = 0; i < 4; i++)
    {
        char text[64];

        if (i < currentStep)
        {
            int buttonIndex = correctAnser[i];

            sprintf_s(text, "%d. %s", i + 1, colorNames[buttonIndex]);
        }
        else
        {
            sprintf_s(text, "%d. ---", i + 1);
        }

        DrawString(x, y + 50 + i * 50, text, GetColor(255, 255, 255));
    }
}


// 当たり判定
bool Gimmic::CheckCollision(int playerX, int playerY, const Button& button)
{
    // ボタンの中心座標
    int centerX = button.pos_x + button.width / 2;
    int centerY = button.pos_y + button.height / 2;

    // プレイヤーの中心とボタンの中心の距離
    float dx = (float)(playerX - centerX);
    float dy = (float)(playerY - centerY);

    float distance = sqrt(dx * dx + dy * dy);

    // プレイヤーとボタンの半径
    float playerRadius = 25.0f;
    float buttonRadius = (float)(button.width < button.height
        ? button.width : button.height) / 2.0f;

    return distance <= playerRadius + buttonRadius;
}


// 更新処理
void Gimmic::Update(int playerX, int playerY)
{
    if (isClear)
    {
        return;
    }

    for (int i = 0; i < buttons.size(); i++)
    {
        Button& button = buttons[i];

        // 既に押されたボタンは無視
        if (button.pushed)
        {
            continue;
        }

        // プレイヤーが接触したか
        if (CheckCollision(playerX, playerY, button))
        {
            // 正解の順番か確認
            if (i == correctAnser[currentStep])
            {
                button.pushed = true;
                currentStep++;

                // 4つすべて押した
                if (currentStep >= 4)
                {
                    isClear = true;
                }
            }
            else
            {
                // 間違えたら最初から
                currentStep = 0;

                for (auto& b : buttons)
                {
                    b.pushed = false;
                }
            }

            break;
        }
    }
}


// 描画処理
void Gimmic::Draw() const
{
    for (const auto& button : buttons)
    {
        if (button.graph_hnd != -1)
        {
            DrawGraph(
                button.pos_x,
                button.pos_y,
                button.graph_hnd,
                TRUE
            );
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

    // 押した順番を表示
    DrawInputOrder();
}