#include "StartGameState.h"
#include "TitleState.h"
#include "GameManager.h"
#include "Dxlib.h"

#include <cmath>
#include <algorithm>

namespace
{
	constexpr int SHOT_INTERVAL = 8;   // 連射間隔（フレーム）
}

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

	bullets.clear();
	isShooting = false;
	shotCooldown = 0;
	SetMouseDispFlag(FALSE);   // 標準カーソルを隠して自前の照準を描く

}

void StartGameState::Input()
{
	key.Read();	//	キーの読み込み
	mouse.Read();   // 追加
}

void StartGameState::Update()
{
	player.Move();
	// ギミック更新
	gimmic.Update(player.GetX(), player.GetY());

	// 左クリックで発射開始、右クリックで解除
	if (mouse.PressLeft())  isShooting = true;
	if (mouse.PressRight()) isShooting = false;

	if (shotCooldown > 0) shotCooldown--;

	if (isShooting && shotCooldown <= 0)
	{
		// プレイヤー → マウス位置 の方向ベクトルを正規化
		float dx = (float)(mouse.GetX() - player.GetX());
		float dy = (float)(mouse.GetY() - player.GetY());
		float len = std::sqrt(dx * dx + dy * dy);

		if (len > 0.0f)   // カーソルがプレイヤーと重なっている時は撃たない
		{
			bullets.emplace_back((float)player.GetX(), (float)player.GetY(),
				dx / len, dy / len);
			shotCooldown = SHOT_INTERVAL;
		}
	}

	// 弾の更新と画面外の弾の削除
	for (auto& b : bullets) b.Update();
	bullets.erase(
		std::remove_if(bullets.begin(), bullets.end(),
			[](const Bullet& b) { return !b.IsAlive(); }),
		bullets.end());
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

	// 弾
	for (const auto& b : bullets) b.Draw();

	// 照準（発射中は赤、停止中は白）
	int mx = mouse.GetX();
	int my = mouse.GetY();
	unsigned int col = isShooting ? GetColor(255, 60, 60) : GetColor(255, 255, 255);
	DrawCircle(mx, my, 12, col, FALSE);
	DrawLine(mx - 18, my, mx + 18, my, col);
	DrawLine(mx, my - 18, mx, my + 18, col);
}
