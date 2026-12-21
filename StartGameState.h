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
#include "Room.h"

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

    //  キー
    KeyReader key;
    //  マウス
    MouseReader mouse;             
    //  プレイヤー
    Player player;     
    //  敵　複数体
    std::vector<Enemy> enemys;    
    //  ギミック
    Gimmic gimmic;
    //  弾
    std::vector<Bullet> bullets;   
    bool isShooting = false;        //  発射中フラグ
    int shotCooldown = 0;           //  連射間隔カウンタ
    int aimX = 0;
    int aimY = 0;
    //  背景マップ
    Room room;                     

public:

    StartGameState(GameManager* mgr)
        :GameState(mgr){}

    ~StartGameState();

    void Init() override;
    void Input()override;
    void Update() override;
    void Draw() override;

};

