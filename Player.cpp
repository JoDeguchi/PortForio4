#include "Player.h"
#include "Dxlib.h"
#include <cmath>
#include <algorithm>

namespace
{
	//	プレイヤーの移動スピード
	constexpr float MOVE_SPEED = 3.0f;
	//	プレイヤーの半径
	constexpr int PLAYER_RADIUS = 25;

	//	左右移動可能範囲
	constexpr int AREA_LEFT = 120;		constexpr int AREA_RIGHT = 1550;
	//	上下移動可能範囲
	constexpr int AREA_TOP = 250; 		constexpr int AREA_BOTTOM = 770;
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

	//	移動範囲の制限（円が四角形からはみ出さないようにする）
	pos_x = std::clamp(pos_x, AREA_LEFT + PLAYER_RADIUS, AREA_RIGHT - PLAYER_RADIUS);
	pos_y = std::clamp(pos_y, AREA_TOP + PLAYER_RADIUS, AREA_BOTTOM - PLAYER_RADIUS);

}

void Player::Draw() const
{
	DrawCircle(pos_x, pos_y, 25, GetColor(0, 0, 255), true);
}