#pragma once

class Bullet
{
private:
	float x, y;     // 座標
	float vx, vy;   // 速度
	//	画面外にいったら消す用の変数
	bool alive = true;

public:
	Bullet(float startX, float startY, float dirX, float dirY);

	void Update();
	void Draw() const;

	bool IsAlive() const { return alive; }
	float GetX() const { return x; }
	float GetY() const { return y; }
	static constexpr float RADIUS = 5.0f;   // 当たり判定用
};