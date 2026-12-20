#pragma once
#include "GameState.h"
#include "KeyReader.h"
#include <vector>
#include "MouseReader.h"
#include "Graph.h"
#include "Player.h"
#include "Enemy.h"
#include "Gimmic.h"
#include "Bullet.h" 

class StartGameState :public GameState
{
private:
    //  ゲーム本編
    enum Phase
    {
        PLAY,        //  プレイ
        CLEAR,       //  クリア
        GAMEOVER,   //　ゲームオーバー  
    };

    KeyReader key;
    MouseReader mouse;              //  マウス

    std::vector<GraphDraw> graphs;  //  描画する画像をまとめて

    Player player;                  //  プレイヤー
    std::vector<Enemy> enemys;       //  敵　複数体
    Gimmic gimmic;
    
    std::vector<Bullet> bullets;    //  弾
    bool isShooting = false;        //  発射中フラグ
    int shotCooldown = 0;           //  連射間隔カウンタ
    int aimX = 0;
    int aimY = 0;

public:

    StartGameState(GameManager* mgr)
        :GameState(mgr){}

   // ~StartGameState();

    void Init() override;
    void Input()override;
    void Update() override;
    void Draw() override;

};

