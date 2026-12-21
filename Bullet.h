#pragma once

class Bullet
{
private:
	float x, y;     // 座標
	float vx, vy;   // 速度
	//	壁にあたったら消す
	bool alive = true;

public:
	Bullet(float startX, float startY, float dirX, float dirY);

	void Update();
	void Draw() const;

	//	壁にあたったら消す
	bool IsAlive() const { return alive; }
	float GetX() const { return x; }
	float GetY() const { return y; }
	static constexpr float RADIUS = 5.0f;   // 当たり判定用
};