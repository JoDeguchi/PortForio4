#pragma once

//	弾
class Bullet
{
private:
	float x, y;     // 座標
	float vx, vy;   // 速度
	//	壁にあたったら消す
	bool wallHitAlive = true;

public:
	//	コンストラクタ（開始場所、方向）
	Bullet(float startX, float startY, float dirX, float dirY);

	void Update();
	void Draw() const;

	//	壁にあたったら消す
	bool IsWallHit() const { return wallHitAlive; }
	float GetX() const { return x; }
	float GetY() const { return y; }

	// 当たり判定用
	static constexpr float RADIUS = 5.0f;  
};