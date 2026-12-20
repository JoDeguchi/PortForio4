#include "Player.h"
#include "Dxlib.h"
#include <cmath>

namespace
{
	constexpr float MOVE_SPEED = 3.0f;
}

Player::Player(int x,int y)
{
	SetPos(x,y);
}

void Player::SetPos(int x,int y)
{
	pos_x = x;
	pos_y = y;
}

void Player::Move()
{
	float mvx = 0; 
	float mvy = 0;

	if (CheckHitKey(KEY_INPUT_A))	mvx -= 1;
	if (CheckHitKey(KEY_INPUT_D))	mvx += 1;
	if (CheckHitKey(KEY_INPUT_W))	mvy -= 1;
	if (CheckHitKey(KEY_INPUT_S))	mvy += 1;

	float len = sqrt(mvx * mvx + mvy * mvy);

	//	斜め移動正規化
	if (len > 0.0f) {
		
		pos_x += (int)((mvx / len) * MOVE_SPEED);
		pos_y += (int)((mvy / len) * MOVE_SPEED);
	}

}

void Player::Draw() const
{
	DrawCircle(pos_x, pos_y, 25, GetColor(0, 0, 255), true);
}