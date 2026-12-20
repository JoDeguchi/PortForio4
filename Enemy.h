#pragma once

class Enemy
{
private:

	//	座標
	int pos_x = 0; int pos_y = 0;
	bool haveHint = false;

public:

	Enemy() {};
	Enemy(int x, int y,bool hint);

	void SetPos(int x, int y);
	void Move();
	void Draw() const;
};