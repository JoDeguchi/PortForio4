#include "StartGameState.h"
#include "TitleState.h"
#include "GameManager.h"
#include "Dxlib.h"

#include <cmath>
#include <algorithm>

namespace
{
	// 連射間隔
	constexpr int SHOT_INTERVAL = 20;  
}

StartGameState::~StartGameState()
{

}

void StartGameState::Init()
{
	//	マップ（背景）
	room.Init();
	// ボタンギミック
	buttonGimmic.Init();
	//	マシンギミック
	machine.Init();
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
	//	必要ないけどデバッグ用
	room.Update();
	machine.Update();
	//	プレイヤーの移動WASD
	player.Move();
	// ギミック更新
	buttonGimmic.Update(player.GetX(), player.GetY());


	// 左クリックで発射開始
	if (mouse.PressLeft())
	{
		isShooting = true;
		//	マウス位置固定
		aimX = mouse.GetX();
		aimY = mouse.GetY();
	}
	//	右クリックで解除
	if (mouse.PressRight()) isShooting = false;

	//	射撃までのクールダウンを減らす
	if (shotCooldown > 0) shotCooldown--;

	//	射撃可能のときかつクールダウンが０のとき
	if (isShooting && shotCooldown <= 0)
	{
		//　照準ープレイヤー位置
		float dx = (float)(aimX - player.GetX());
		float dy = (float)(aimY - player.GetY());
		//	ベクトル正規化
		float len = std::sqrt(dx * dx + dy * dy);
		// カーソルがプレイヤーと重なっている時は撃たない
		if (len > 0.0f)  
		{
			// 弾を生成(速度を一定にするためにlenで方向ベクトル割る)
			Bullet bullet((float)player.GetX(),(float)player.GetY(),
				dx / len, dy / len);

			// 弾をvectorに追加
			bullets.push_back(bullet);
			//	クールダウンに戻す
			shotCooldown = SHOT_INTERVAL;
		}
	}

	// 弾の更新
	for (auto& b : bullets) b.Update();
	//	死んだ弾の削除
	std::erase_if(bullets, [](const Bullet& b) { return !b.IsWallHit(); });
}

void StartGameState::Draw()
{
	//	背景マップ
	room.Draw();
	// ボタンギミック
	buttonGimmic.Draw();
	//	マシンギミック
	machine.Draw();
	//	プレイヤー
	player.Draw();
	//	敵
	for (const auto& enemy : enemys)
	{
		enemy.Draw();
	}
	// 弾
	for (const auto& b : bullets) b.Draw();

	// 照準
	//	isShootingがtrueのときはaim、falseのときはmouse.Get()
	int mx = isShooting ? aimX : mouse.GetX();
	int my = isShooting ? aimY : mouse.GetY();

	//	照準の描画
	unsigned int col = isShooting ? GetColor(255, 60, 60) : GetColor(255, 255, 255);
	DrawCircle(mx, my, 12, col, FALSE);
	DrawLine(mx - 18, my, mx + 18, my, col);
	DrawLine(mx, my - 18, mx, my + 18, col);
}
