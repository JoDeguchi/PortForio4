#include "Bullet.h"
#include "Dxlib.h"

namespace
{
	constexpr float BULLET_SPEED = 12.0f;
}

// dirX, dirY は正規化済みの方向ベクトル
Bullet::Bullet(float startX, float startY, float dirX, float dirY)
	: x(startX), y(startY)
	, vx(dirX* BULLET_SPEED), vy(dirY* BULLET_SPEED)
{
}

void Bullet::Update()
{
	x += vx;
	y += vy;

	// 画面外に出たら消す
	int w, h;
	GetDrawScreenSize(&w, &h);
	if (x < -RADIUS || x > w + RADIUS || y < -RADIUS || y > h + RADIUS)
	{
		alive = false;
	}
}

void Bullet::Draw() const
{
	DrawCircleAA(x, y, RADIUS, 16, GetColor(255, 255, 0), TRUE);
}