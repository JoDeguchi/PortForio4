#include "Bullet.h"
#include "Dxlib.h"
#include "Config.h"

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

	// 壁にあたったら消す
	if (x < AREA_LEFT || x > AREA_RIGHT || y < AREA_TOP || y > AREA_BOTTOM)
	{
		wallHitAlive = false;
	}
}

void Bullet::Draw() const
{
	//	円で弾を描画
	DrawCircleAA(x, y, RADIUS, 5, GetColor(255, 255, 0), TRUE);
}