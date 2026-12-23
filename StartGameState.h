#pragma once
#include "GameState.h"
#include "KeyReader.h"
#include <vector>
#include "MouseReader.h"
#include "Graph.h"
#include "Player.h"
#include "Enemy.h"
#include "ButtonGimmic.h"
#include "Bullet.h" 
#include "Room.h"
#include "MachineGimmic.h"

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
    //  背景マップ
    Room room;
    //  マシンギミック
    MachineGimmic machine;
    //  プレイヤー
    Player player;     
    //  敵　複数体
    std::vector<Enemy> enemys;    
    //  ギミック
    ButtonGimmic buttonGimmic;
    //  弾
    std::vector<Bullet> bullets;   
    //  発射中フラグ
    bool isShooting = false;       
    //  連射間隔カウンタ
    int shotCooldown = 0;         
    //  ターゲット集中
    int aimX = 0;   int aimY = 0;
                   
public:

    StartGameState(GameManager* mgr)
        :GameState(mgr){}

    ~StartGameState();

    void Init() override;
    void Input()override;
    void Update() override;
    void Draw() override;

};

