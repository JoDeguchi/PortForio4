#include "StartGameState.h"
#include "TitleState.h"
#include "GameManager.h"
#include "Dxlib.h"


void StartGameState::Init()
{

	graphs.push_back(GraphDraw("data/haikei.png", 0, 0));		//	背景
	
	// ギミック初期化
	gimmic.Init();

	player = Player(200, 500);

	enemys.push_back(Enemy(1500, 300,false));
	enemys.push_back(Enemy(1550, 320, false));
	enemys.push_back(Enemy(1500, 720, false));
	enemys.push_back(Enemy(1550, 700, false));
	enemys.push_back(Enemy(1550, 750,true));

}

void StartGameState::Input()
{
	key.Read();	//	キーの読み込み
}

void StartGameState::Update()
{
	player.Move();
	// ギミック更新
	gimmic.Update(player.GetX(), player.GetY());
}

void StartGameState::Draw()
{
	for(const auto& graph : graphs)
	{
		graph.Draw();
	}

	// ギミック
	gimmic.Draw();

	player.Draw();
	

	for (const auto& enemy : enemys)
	{
		enemy.Draw();
	}
}
