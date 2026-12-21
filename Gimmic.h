#pragma once
#include "DxLib.h"
#include <vector>

class Gimmic
{
private:

    // ボタン情報
    //  複数個あるんで構造体で情報をまとめる
    struct Button
    {
        int graph_hnd = -1;

        int pos_x = 0;
        int pos_y = 0;

        int width = 0;
        int height = 0;

        bool pushed = false;
    };

    //  配列
    std::vector<Button> buttons;

    // 正解の順番
    // 赤 → 青 → 黄 → 緑
    const int correctAnser[4] = { 0, 1, 3, 2 };

    // 現在何個正解したか
    int currentStep = 0;

    // ギミック解除済みか
    bool isClear = false;

    // プレイヤーとの当たり判定
    bool CheckCollision(int playerX, int playerY, const Button& button);

    //  ギミック解除失敗したか
    bool failed = false;
    //  警告タイマー
    int failed_timer = 0;

public:

    Gimmic() {};
    ~Gimmic();

    void Init();
    void Update(int playerX, int playerY);
    void Draw() const;

    // 押した色の表示
    void DrawInputOrder() const;

};