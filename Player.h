#pragma once

//	プレイヤー
class Player
{
private:

	//	座標
	int pos_x = 0; int pos_y = 0;

public:

	Player() {};
	Player(int x,int y);

	//	座標
	void SetPos(int x,int y);
	//	プレイヤーの移動（ＷＡＳＤ）
	void Move();
	//	いったん円で描画
	void Draw() const;

	int GetX() const { return pos_x; }
	int GetY() const { return pos_y; }
};