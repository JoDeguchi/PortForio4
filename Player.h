#pragma once

class Player
{
private:

	//	座標
	int pos_x = 0; int pos_y = 0;

public:

	Player() {};
	Player(int x,int y);

	void SetPos(int x,int y);
	void Move();
	void Draw() const;

	int GetX() const { return pos_x; }
	int GetY() const { return pos_y; }
};