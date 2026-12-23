#pragma once
#include "DxLib.h"
#include <vector>

class Gimmic
{
private:

    // ボタン情報　（画像ハンドル、座標、幅高さ、pushフラグ）
    // 複数個あるんで構造体で情報をまとめる
    struct Button
    {
        //  画像ハンドル
        int graph_hnd = -1;
        //  座標
        int pos_x = 0;
        int pos_y = 0;
        //  長さ
        int width = 0;
        int height = 0;
        //  ボタン押しているか
        bool pushed = false;
    };

    //  ボタンの配列
    std::vector<Button> buttons;
    // 正解の順番
    // 赤 → 青 → 黄 → 緑（仮）
    const int correctAnser[4] = { 0, 1, 3, 2 };
    // 現在何個正解したか
    int currentStep = 0;
    // ギミック解除済みか
    bool isClear = false;
    //  ギミック解除失敗したか
    bool failed = false;
    //  警告タイマー
    int failed_timer = 0;

    //  -------------------------------------------------
    //  関数

    //  ボタンの読み込み（画像）
    void LoadBottan();
    //  ボタン失敗したときのリセット
    void ResetProgress();
    //  警告タイマーの更新
    void UpdateFailedTimer();
    // プレイヤーとボタンの当たっているかのフラグ
    bool CheckCollision(int playerX, int playerY, const Button& button);
    //  ボタンとの接触判定関数
    void HandleButtonInput(int playerX, int playerY);
    //  ボタン入力の処理
    void PressButton(int index);
  

public:

    Gimmic() {};
    ~Gimmic();

    void Init();
    //  ギミックボタンのあたり判定などギミックの更新処理
    void Update(int playerX, int playerY);
    void Draw() const;

    // 押した色の表示
    void DrawInputOrder() const;

};