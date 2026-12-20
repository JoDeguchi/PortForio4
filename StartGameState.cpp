#include "StartGameState.h"
#include "TitleState.h"
#include "GameManager.h"
#include "Dxlib.h"

#include <cmath>
#include <algorithm>

namespace
{
	constexpr int SHOT_INTERVAL = 20;   // 連射間隔（フレーム）
}

void StartGameState::Init()
{
	//	背景
	graphs.push_back(GraphDraw("data/haikei.png", 0, 0));		
	// ギミック
	gimmic.Init();
	//	プレイヤー
	player = Player(200, 500);
	//	敵（仮）
	enemys.push_back(Enemy(1500, 300,false));
	enemys.push_back(Enemy(1550, 320, false));
	enemys.push_back(Enemy(1500, 720, false));
	enemys.push_back(Enemy(1550, 700, false));
	enemys.push_back(Enemy(1550, 750,true));
	//	弾関係
	bullets.clear();
	isShooting = false;
	shotCooldown = 0;
	
}

void StartGameState::Input()
{
	key.Read();		//	キーの読み込み
	mouse.Read();   //	マウスの読み込み
}

void StartGameState::Update()
{
	//	プレイヤーの移動WASD
	player.Move();
	// ギミック更新
	gimmic.Update(player.GetX(), player.GetY());

	// 左クリックで発射開始、右クリックで解除
	if (mouse.PressLeft())
	{
		isShooting = true;
		aimX = mouse.GetX();
		aimY = mouse.GetY();
	}
	if (mouse.PressRight()) isShooting = false;

	//	０になったら発射
	if (shotCooldown > 0) shotCooldown--;

	//	射撃可能のときかつクールダウンが０のとき
	if (isShooting && shotCooldown <= 0)
	{
		//　照準固定する
		float dx = (float)(aimX - player.GetX());
		float dy = (float)(aimY - player.GetY());
		//	ベクトル正規化
		float len = std::sqrt(dx * dx + dy * dy);

		if (len > 0.0f)   // カーソルがプレイヤーと重なっている時は撃たない
		{
			//	プレイヤーの手前から
			bullets.emplace_back((float)player.GetX(), (float)player.GetY(),
				dx / len, dy / len);
			//	クールダウンに
			shotCooldown = SHOT_INTERVAL;
		}
	}

	// 弾の更新
	for (auto& b : bullets) b.Update();
	//	死んだ弾の削除
	std::erase_if(bullets, [](const Bullet& b) { return !b.IsAlive(); });
}

void StartGameState::Draw()
{
	//	背景とか
	for(const auto& graph : graphs)
	{
		graph.Draw();
	}
	// ギミック
	gimmic.Draw();
	//	プレイヤー
	player.Draw();
	//	敵
	for (const auto& enemy : enemys)
	{
		enemy.Draw();
	}
	// 弾
	for (const auto& b : bullets) b.Draw();

	// 照準（発射中は赤、停止中は白）
	int mx = isShooting ? aimX : mouse.GetX();
	int my = isShooting ? aimY : mouse.GetY();

	//	照準の描画
	unsigned int col = isShooting ? GetColor(255, 60, 60) : GetColor(255, 255, 255);
	DrawCircle(mx, my, 12, col, FALSE);
	DrawLine(mx - 18, my, mx + 18, my, col);
	DrawLine(mx, my - 18, mx, my + 18, col);
}
