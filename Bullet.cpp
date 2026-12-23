#include "Bullet.h"
#include "Dxlib.h"

namespace
{
	//	弾速
	constexpr float BULLET_SPEED = 12.0f;
}

// dirX, dirY は方向ベクトル
Bullet::Bullet(float startX, float startY, float dirX, float dirY)
	: x(startX), y(startY), vx(dirX* BULLET_SPEED), vy(dirY* BULLET_SPEED)
{
}

void Bullet::Update()
{
	//	移動
	x += vx;
	y += vy;

	//	画像サイズ取得
	int w, h;
	GetDrawScreenSize(&w, &h);
	// 画面外に出たら消す
	if (x < -RADIUS || x > w + RADIUS || y < -RADIUS || y > h + RADIUS)
	{
		wallHitAlive = false;
	}
}

void Bullet::Draw() const
{
	//	円で弾を描画
	DrawCircleAA(x, y, RADIUS, 5, GetColor(255, 255, 0), TRUE);
}