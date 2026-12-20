#include "Enemy.h"
#include "Dxlib.h"
#include <cmath>

namespace
{
	//constexpr float MOVE_SPEED = 3.0f;
}

Enemy::Enemy(int x, int y,bool hint)
{
	SetPos(x, y);
	haveHint=hint;
}

void Enemy::SetPos(int x, int y)
{
	pos_x = x;
	pos_y = y;
}

void Enemy::Move()
{
	

}

void Enemy::Draw() const
{
	DrawCircle(pos_x, pos_y, 25, GetColor(200, 20, 0), true);

	//	ヒントを持っている敵は色変えている
	if (haveHint)
	{
		DrawCircle(pos_x, pos_y, 25, GetColor(0, 200, 0), true);
	}
}